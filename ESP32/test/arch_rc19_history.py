"""Strict inverse of RC19 source-owner relocation for immutable history SHA tests.

Only historical test code calls this. The real firmware still has no GNU alias
for getLine/view and the frozen Git blobs are never edited or relaxed.
"""


# Exact diagnostic addition, not a broad conditional-source filter.
RES60_P70_SCOPE = b'''#if defined(DOOMRPG_RES60_P1_DIAGNOSTIC) && DOOMRPG_RES60_P1_DIAGNOSTIC
int EspNativeDynamicLineRender_runSettledReadScope(int (*compose)(void*),void* context) {
    const EspMapRuntimeView* map=EspMapRuntime_view();
    const EspMapLineStateView* state=EspMapLineState_viewBase();
    if (!compose || !map || !map->arena || !state ||
        state->lineCount!=map->lineCount || EspNativeDoorAnimator_hasPendingFrames() ||
        !beginDynamicPreview()) return 0;
    const uint8_t* arena=map->arena;
    const uint8_t* openBits=state->openBits;
    const uint32_t arenaFNV=map->arenaFNV1a,stateFNV=state->stateFNV1a;
    const uint32_t openCount=state->openCount,lockedCount=state->lockedCount;
    const int rendered=compose(context);
    const int ok=endDynamicPreview(rendered,"res60-settled");
    map=EspMapRuntime_view();
    state=EspMapLineState_viewBase();
    return ok && dynamicAnimatedLineReads==0U && !EspNativeDoorAnimator_hasPendingFrames() &&
        map && state && map->arena==arena && map->arenaFNV1a==arenaFNV &&
        state->openBits==openBits && state->stateFNV1a==stateFNV &&
        state->openCount==openCount && state->lockedCount==lockedCount &&
        state->lineCount==map->lineCount;
}
#endif

'''


def restore_pre_res60_p70_scope(source: bytes) -> bytes:
    if b"EspNativeDynamicLineRender_runSettledReadScope(" not in source:
        return source
    assert source.count(RES60_P70_SCOPE) == 1, "P70 guarded settled scope drift"
    return source.replace(RES60_P70_SCOPE, b"", 1)


def restore_pre_rc19_dynamic(source: bytes) -> bytes:
    source = restore_pre_res60_p70_scope(source)
    steps = (
        (b"int EspMapRuntime_getLineBase(",
         b"int __real_EspMapRuntime_getLine(", 1),
        (b"const EspMapLineStateView* EspMapLineState_viewBase(void);",
         b"const EspMapLineStateView* __real_EspMapLineState_view(void);", 1),
        (b"int EspMapRuntime_getLine(",
         b"int __wrap_EspMapRuntime_getLine(", 1),
        (b"EspMapRuntime_getLineBase(index, outLine)",
         b"__real_EspMapRuntime_getLine(index, outLine)", 1),
        (b"const EspMapLineStateView* EspMapLineState_view(void)",
         b"const EspMapLineStateView* __wrap_EspMapLineState_view(void)", 1),
        (b"EspMapLineState_viewBase()",
         b"__real_EspMapLineState_view()", 2),
    )
    for newer, older, count in steps:
        assert source.count(newer) == count, ("RC19 historical inverse drift", newer)
        source = source.replace(newer, older)
    return source
