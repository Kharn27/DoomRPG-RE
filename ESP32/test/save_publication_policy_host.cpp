// P0e: test the actual candidate body with a controlled file-operation model.
#include "esp_save_publication.h"
#include <array>
#include <cassert>
#include <cstdio>

using File = EspSaveFile;
using State = EspSaveFileState;
using Result = EspSavePublishResult;
enum class Content { Absent, Invalid, Old, New };
enum class Fault { None, Before, After, CutBefore, CutAfter };
struct Cut {};
struct IO {
    std::array<Content, 3> files;
    const bool mustPreserve;
    unsigned calls = 0, target = 0;
    Fault fault = Fault::None;
    bool hit = false;
    bool primaryVerified = false;
    unsigned oldMutations = 0;

    static unsigned index(File f) { return static_cast<unsigned>(f); }
    Content& at(File f) { return files[index(f)]; }
    bool good(File f) {
        return at(f) == Content::Old || at(f) == Content::New;
    }
    void invariant() {
        // Every operation boundary, not just the final result.
        assert(!mustPreserve || good(File::Primary) || good(File::Backup));
    }
    bool begin() {
        invariant();
        ++calls;
        if (calls != target || fault == Fault::None) return true;
        hit = true;
        if (fault == Fault::CutBefore) throw Cut{};
        return fault != Fault::Before;
    }
    bool end() {
        invariant();
        if (calls != target) return true;
        if (fault == Fault::CutAfter) throw Cut{};
        return fault != Fault::After;
    }
    State classify(File f) {
        if (!begin()) return State::Indeterminate;
        const Content c = at(f);
        if (!end()) return State::Indeterminate;
        if (c == Content::Absent) return State::Absent;
        if (c == Content::Invalid) return State::Invalid;
        return State::Valid;
    }
    bool erase(File f) {
        if (!begin()) return false;
        if (f != File::Temp) ++oldMutations;
        if (f == File::Backup && good(f))
            assert(good(File::Primary)); // no sole-good backup deletion
        at(f) = Content::Absent;
        return end();
    }
    bool move(File a, File b) {
        if (!begin()) return false;
        assert(at(a) != Content::Absent && at(b) == Content::Absent);
        ++oldMutations;
        at(b) = at(a);
        at(a) = Content::Absent;
        return end();
    }
    bool writeTemp() {
        if (!begin()) return false;
        assert(at(File::Temp) == Content::Absent);
        at(File::Temp) = Content::New;
        return end();
    }
    bool verify(File f) {
        if (!begin()) return false;
        const bool ok = at(f) == Content::New;
        if (!end()) return false;
        if (ok && f == File::Primary) primaryVerified = true;
        return ok;
    }
};

static IO fixture(Content p, Content b, Content t) {
    return {{p, b, t}, p == Content::Old || b == Content::Old};
}

int main() {
    unsigned clean = 0, failed = 0, cuts = 0, preserved = 0;
    unsigned refused = 0, recovery = 0, committed = 0, cleanup = 0;
    for (auto p : {Content::Absent, Content::Invalid, Content::Old}) {
        for (auto b : {Content::Absent, Content::Invalid, Content::Old}) {
            for (auto t : {Content::Absent, Content::Invalid, Content::New}) {
                auto nominal = fixture(p, b, t);
                assert(EspSave_publish(nominal) == Result::Committed);
                assert(nominal.at(File::Primary) == Content::New);
                assert(nominal.at(File::Backup) == Content::Absent);
                assert(nominal.at(File::Temp) == Content::Absent);
                assert(nominal.primaryVerified);
                ++clean;
                // Inject one failure (before or after effect), or interrupt
                // between abstract operations. This is not a physical FAT cut.
                for (unsigned point = 1; point <= nominal.calls; ++point) {
                    for (auto mode : {Fault::Before, Fault::After,
                                      Fault::CutBefore, Fault::CutAfter}) {
                        auto io = fixture(p, b, t);
                        io.target = point;
                        io.fault = mode;
                        try {
                            auto result = EspSave_publish(io);
                            assert(mode == Fault::Before || mode == Fault::After);
                            ++failed;
                            switch (result) {
                            case Result::RefusedPreserved:
                                ++refused;
                                assert(!io.primaryVerified);
                                break;
                            case Result::RecoveryRequired:
                                ++recovery;
                                assert(!io.primaryVerified);
                                if (io.mustPreserve)
                                    assert(io.at(File::Backup) == Content::Old ||
                                           io.at(File::Primary) == Content::Old);
                                break;
                            case Result::Committed:
                                ++committed;
                                assert(io.primaryVerified);
                                break;
                            case Result::CommittedCleanupPending:
                                ++cleanup;
                                assert(io.primaryVerified);
                                assert(io.at(File::Primary) == Content::New);
                                break;
                            }
                        } catch (const Cut&) {
                            assert(mode == Fault::CutBefore || mode == Fault::CutAfter);
                            ++cuts;
                        }
                        assert(io.hit);
                        io.invariant();
                        if (io.mustPreserve) ++preserved;
                        if (point <= 2) {
                            assert(io.oldMutations == 0);
                            assert(io.at(File::Primary) == p && io.at(File::Backup) == b);
                        }
                    }
                }
            }
        }
    }
    // A partial temp write is a separate leaf outcome (not just false after
    // a complete write): it must not affect old paths.
    struct Partial : IO {
        bool writeTemp() {
            at(File::Temp) = Content::Invalid;
            invariant();
            return false;
        }
    } partial{fixture(Content::Invalid, Content::Old, Content::Absent)};
    assert(EspSave_publish(partial) == Result::RefusedPreserved);
    assert(partial.at(File::Backup) == Content::Old);
    assert(clean == 27 && failed > 0 && cuts == failed && preserved > 0);
    assert(refused > 0 && recovery > 0 && cleanup > 0 && committed == 0);
    std::printf("PASS P0e policy clean=%u fault=%u cut=%u preserve=%u "
                "refused=%u recovery=%u cleanup=%u partial=1\n",
                clean, failed, cuts, preserved, refused, recovery, cleanup);
}
