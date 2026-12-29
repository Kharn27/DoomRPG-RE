"""Exact inverse of staged GIB repaint for the frozen SDL-F27 check."""

from hashlib import sha256

CHANGES = (
    (
        'static int gibUsesBerserk(void) {\n'
        '    const EspNativeGameplayPlayerState* player =\n'
        '        EspNativeGameplayPlayerState_view();\n'
        '    return player != NULL && player->active == 1U &&\n'
        '           player->berserkerTics != 0U;\n'
        '}\n'
        '\n',
        '',
    ),
    (
        '                                      uint8_t* outFallback, int warmOnly) {\n',
        '                                      uint8_t* outFallback) {\n',
    ),
    (
        '    if (warmOnly && (!originalGibs24Ready ||\n'
        '                     (gibUsesBerserk() && !originalGibs24BerserkReady))) {\n'
        '        EspAssetPack_close();\n'
        '        return 0U;\n'
        '    }\n',
        '',
    ),
    (
        '        if (gibUsesBerserk()) {\n',
        '        const EspNativeGameplayPlayerState* player =\n'
        '            EspNativeGameplayPlayerState_view();\n'
        '        if (player != NULL && player->active == 1U &&\n'
        '            player->berserkerTics != 0U) {\n',
    ),
    (
        '                if (!warmOnly && originalGibs24Report == 0U) {\n',
        '                if (originalGibs24Report == 0U) {\n',
    ),
    (
        '                              uint8_t distance, int* complete) {\n',
        '                              uint8_t distance) {\n',
    ),
    (
        '    if (complete != NULL) *complete = 0;\n',
        '',
    ),
    (
        '                                  ageMs,distance,&fallback,complete != NULL);\n',
        '                                  ageMs,distance,&fallback);\n',
    ),
    (
        '        if (complete != NULL) {\n'
        '            *complete = fallback == 0U;\n'
        '            return pixels;\n'
        '        }\n',
        '',
    ),
    (
        '                           0U,distance,NULL);\n',
        '                           0U,distance);\n',
    ),
    (
        '                           gibFxOwner.activeDistance,NULL);\n',
        '                           gibFxOwner.activeDistance);\n',
    ),
)

def restore_pre_gib_repaint(data):
    start = b"#if defined(ESP_PLATFORM)\n_Static_assert(sizeof(EspNativeGameplayGibRepaintCandidate)"
    end = b"static void decorateActiveHit(void) {"
    assert data.count(start) == data.count(end) == 1
    first = data.index(start)
    last = data.index(end, first)
    assert sha256(data[first:last]).hexdigest() == "92cfa3a7db6ab3d21eba672baaf0eb011115c3a6acb6780dc20225ecbc57e2d6"
    data = data[:first] + data[last:]
    for new, old in reversed(CHANGES):
        new, old = new.encode(), old.encode()
        assert data.count(new) == 1, "GIB repaint exact source inverse drift"
        data = data.replace(new, old, 1)
    return data
