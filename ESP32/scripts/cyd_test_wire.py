"""Strict positional wire decoding. No success decision is made here."""
import re

SPEC = re.compile(r"%llu|%s|%(?:0[1-8])?l?[udx]")
ID = re.compile(r"[1-9][0-9]*")

def validate(token, spec):
    # Reviewed %s values are single ASCII tokens (names, paths, enums).
    # No whitespace, '=' or delimiters can inject fields or records.
    if spec=="%s":
        if not re.fullmatch(r"[A-Za-z0-9_./-]{1,96}",token):
            raise ValueError("invalid wire string token")
        return
    if spec=="%llu":
        if not re.fullmatch(r"0|[1-9][0-9]{0,19}",token) or int(token)>2**64-1:
            raise ValueError("invalid wire uint64 field")
        return
    kind = spec[-1]
    width = re.search(r"%0([1-8])", spec)
    width = int(width.group(1)) if width else 0
    if kind == "x":
        if not re.fullmatch(r"[0-9a-f]{1,8}", token):
            raise ValueError("invalid wire hex field")
        n = int(token,16)
        expected = f"{n:0{width}x}" if width else f"{n:x}"
    else:
        if not re.fullmatch(r"-?(?:0|[1-9][0-9]{0,9})",token):
            raise ValueError("invalid wire decimal field")
        n = int(token)
        lo,hi = (-2**31,2**31-1) if kind=="d" else (0,2**32-1)
        if not lo<=n<=hi or width:
            raise ValueError("wire decimal out of range")
        expected = str(n)
    if token != expected:
        raise ValueError("noncanonical wire field")

def decode(line):
    parts = line.split(" ")
    if len(parts)<3 or parts[0]!="W1" or parts[-1]!="!" or not ID.fullmatch(parts[1]):
        raise ValueError("invalid or truncated CYD wire record")
    if len(parts[1])>6:
        raise ValueError("unknown CYD wire ID")
    code = int(parts[1])
    if code not in FORMATS:
        raise ValueError("unknown CYD wire ID")
    template = FORMATS[code]
    specs = SPEC.findall(template)
    tokens = parts[2:-1]
    if len(tokens)!=len(specs):
        raise ValueError("CYD wire field count mismatch")
    for value,spec in zip(tokens,specs):
        validate(value,spec)
    values = iter(tokens)
    return SPEC.sub(lambda _: next(values), template)

def wire_format(code):
    specs = SPEC.findall(FORMATS[code])
    return "[CYDTEST] W1 "+str(code)+(" "+" ".join(specs) if specs else "")+" !\n"

def fixture_encoder():
    """Host only: match historical records for equivalence tests."""
    patterns=[]
    for code,fmt in FORMATS.items():
        p=0
        chunks=[]
        for m in SPEC.finditer(fmt):
            spec=m.group()
            field=r"([A-Za-z0-9_./-]+)" if spec=="%s" else r"([0-9a-f]+)" if spec.endswith("x") else r"(-?[0-9]+)"
            chunks.extend((re.escape(fmt[p:m.start()]),field))
            p=m.end()
        chunks.append(re.escape(fmt[p:]))
        patterns.append((code,re.compile("".join(chunks))))
    def encode(line):
        for code,pattern in patterns:
            m=pattern.fullmatch(line)
            if m:
                tokens=m.groups()
                wire="W1 "+str(code)+(" "+" ".join(tokens) if tokens else "")+" !"
                try:
                    if decode(wire)==line:
                        return wire
                except ValueError:
                    pass
        return line
    return encode

# Stable append-only P7 wire IDs. Never reuse an ID or change its historical
# expansion: old compact captures must remain readable.
FORMATS = {
    1001: "SCRIPT-CURSOR BEGIN map=%u arenaFNV=%08lx effects=modeled session=NOT_STARTED",
    1002: "SCRIPT-CURSOR PASS map=%u rollback=exact immutable=1 effects=not-dispatched",
    1003: "SCRIPT-CURSOR OWNER map=%u idle=%u",
    1004: "SCRIPT-POSE BEGIN map=%u arenaFNV=%08lx tile=%u angle=%u loadMap=%u session=NOT_STARTED",
    1005: "SCRIPT-POSE VERIFIED map=%u immutable=1 script=exact replacement=%u viewIdle=1 turnIdle=1",
    1006: "SCRIPT-POSE OWNER map=%u idle=%u",
    1007: "SCRIPT-DOCTOR DETAIL doctor offset=%u hp=%u->%u/%u state=%u audioDelta=%u rng=exact",
    1008: "SCRIPT-DIALOG CLOSE event=%u offset=%u input=%u expectedResume=%u packOpen=%u",
    1009: "SCRIPT-GIVEMAP BEGIN map=%u event=%u tile=%u first=%u count=%u crc=%08lx firstDialog=%u baselineBytes=%u session=1 checkpoint=none",
    1010: "SCRIPT-GIVEMAP COMMIT map=%u event=%u state=%u reveal=exact",
    1011: "SCRIPT-GIVEMAP PASS map=%u event=%u state=%u repeat=%u missingTargets=%u reveal=exact script=exact player=exact rng=exact rollback=exact immutable=1 saveFileIO=none",
    1012: "SCRIPT-DIALOG WAIT minimum=%u elapsed=%lu",
    1013: "SCRIPT-MODAL BEGIN map=%u cases=%u session=1 audio=intents-only checkpoint=none baselineBytes=%u",
    1014: "SCRIPT-MODAL PASS map=%u cases=%u player=exact script=exact world=exact rng=exact immutable=1 audio=intents-only",
    1015: "SCRIPT-ENTRY PASS map=12 tile=229 angle=192 event=4 global=83 initial=1 rotation=1 flags=4000040f/40000400 string=2 empty=yes state=0 script=exact world=exact facing=real hudClear=real override=no",
    1016: "SCRIPT-ACTIVE PASS map=12 session=1 immutable=1 framebuffer=38400 audio=not-serviced checkpoint=none",
    1017: "SCRIPT-PREVIEW BEGIN map=%u session=1 framebuffer=38400 entry=real audio=not-serviced checkpoint=none baselineBytes=%u",
    1018: "SCRIPT-PREVIEW FRAME map=%u global=%u operand=%08lx tile=%u flags=%08lx event=%u gate=%u eligible=%u viewport=%08lx/%08lx/%08lx poseRollback=exact",
    1019: "SCRIPT-PREVIEW PASS map=%u raw=%u destinations=%u replaced=%u targetEvents=%u changedViews=%u presentations=%u owners=exact arrival=classified-only immutable=1",
    1020: "SCRIPT-SPRITE BEFORE map=8 tile=764 angle=0 event=53 state=0 linked=214 override=no",
    1021: "SCRIPT-ACTIVE PASS map=8 session=1 immutable=1 framebuffer=38400 audio=not-serviced checkpoint=none",
    1022: "PICKUP-BLINK EDGE PASS case=%u item=%u logical=%u phase=%u lit=%u at=%lu dt=%lu mask=%u acks=%u lcd=%lu pending=%u pixels=exact",
    1023: "PICKUP-BLINK REAL PASS case=5 tile=%u seq=%lu logical=%u picked=1 creditDelta=5 serial=1 taken=1 source=synthetic-drop script=exact",
    1024: "PICKUP-BLINK DONE PASS case=5 edges=6 lcd=%lu player=exact turns=exact rng=exact immutable=1 fifo=empty restored=1 source=real-pickup checkpoint=none",
    1025: "PICKUP-BLINK DELAY PASS case=3 phase=0 acks=0 lcd=%lu wait=%lu suppressed=1",
    1026: "PICKUP-BLINK MODAL PASS case=4 phase=0 mask=1 acks=2 lcd=%lu at=%lu dt=%lu hidden=%lu pixels=exact",
    1027: "PICKUP-BLINK DONE PASS case=%u edges=%u lcd=%lu player=exact turns=exact rng=exact immutable=1 fifo=empty restored=1 source=visual-fixture checkpoint=none",
    1028: "MISSION-SECRET FAIL stage=%u restored=%u total=%u line=%u ordinary=%u",
    1029: "MISSION-SECRET PASS map=1 total=%u line=%u ordinary=%u initial=0 ordinaryOnly=0 opened=1 duplicate=1 closed=0 reopened=1 all=%u markAll=1 suppressed=1 rollback=exact locked=exact player=exact script=exact topology=exact immutable=1 source=line-fixture",
    1030: "MISSION-SECRET-COMMAND PASS map=1 line=%u event=%u command=%u opcode=%u before=0 after=1 found=1 total=6 source=bsp-command-base player=exact script=exact locks=exact immutable=1 fnv=%08lx",
    1031: "MISSION-MONSTER-VISIBILITY FAIL stage=original-fnv expected=%08lx got=%08lx",
    1032: "MISSION-MONSTER-VISIBILITY FAIL stage=fixture-shape fnv=%08lx",
    1033: "MISSION-MONSTER-VISIBILITY FAIL stage=transaction applied=%u projected=%u collected=%u hiddenOk=%u restored=%u exact=%u total=%u dead=%u",
    1034: "MISSION-MONSTER-VISIBILITY PASS map=1 sprite=%u total=30 dead=0 hidden=1 alive=1 linked=0 source=topology-fixture rollback=exact records=exact player=exact script=exact immutable=1",
    1035: "MISSION-MONSTER-ARM PASS map=1 sprite=%u tile=%u seq=%lu hp=%u total=30 dead=0 ammo=8 source=bsp rng=fixture-no-refill",
    1036: "MISSION-MONSTER-RESUME PASS map=1 sprite=%u total=30 dead=1 records=exact player=exact pose=exact script=exact immutable=1 repeat=exact queue=empty freshFrame=skipped sound=off visual=corpse alive=0 linked=0 secrets=1 secretTotal=6 lines=exact secretLine=%u lineFNV=%08lx",
    1037: "MISSION-MONSTER-HIT PASS map=1 sprite=%u seq=%lu shot=%u hpBefore=%u hpAfter=%u dead=%u total=30 ammo=%u rngBytes=%d immutable=1 script=exact",
    1038: "PDM-WORKER-BEGIN PASS core=%u rate=22050 gain=%u dmaCount=%u dmaFrames=480 stackBytes=4096 heapBefore=%u heapTask=%u heapOpen=%u heapDriver=%u largest8=%u largestDMA=%u sourceFrames=%u",
    1039: "PDM-LIVE-TURN PASS step=%u seq=%u angle=%u frameFNV=%08x beforeFNV=%08x us=%u heap=%u epoch=%u playing=1 position=stable player=exact immutable=1 queue=empty closed=1 map=%u monsters=%u monsterStable=1 activeBefore=%u activeAfter=%u",
    1040: "PDM-FIXTURE PASS map=1 seq=%u from=904 to=872 next=840 angle=64 worker=idle sourceCommand=262 opcode=16 line=258 lineStable=1 player=exact monsterStable=1 active=0 preflight=1 closed=1 us=%u heap=%u",
    1041: "PDM-LIVE-MOVE PASS step=%u seq=%u map=1 action=%u from=%u to=%u x=%d y=%d us=%u heap=%u epoch=%u playing=1 player=exact monsterStable=1 active=0 empty=1 events=0 closed=1 lineStable=1",
    1042: "PDM-ACTIVE-FIXTURE PASS map=10 route=spawn-north-v1 steps=%u seq=%u tile=%u angle=%u active=%u sprite=%u monsters=%u playerFNV=%08x heap=%u worker=idle immutable=1 closed=1",
    1043: "PDM-ACTIVE-TURN PASS map=10 seq=%u tile=%u angle=%u sprite=%u activeBefore=%u activeAfter=%u scheduledBefore=%u scheduledAfter=%u attacksBefore=%u attacksAfter=%u posBefore=%08x posAfter=%08x hpBefore=%u hpAfter=%u playerFNV=%08x epoch=%u us=%u heap=%u playing=1 immutable=1 closed=1 settled=1 resolved=%u",
    1044: "PDM-LEASE PASS epoch=%u cycles=%u refusals=%u closed=1 valid=1",
    1045: "PDM-WORKER-SFX PASS sent=%u started=%u completed=%u matched=%u mixed=%u clipped=%u flashReads=%u mainFlashReads=%u musicPeak=%u mainFlashFNV=%08x rawPeak=%u musicLimited=%u fontReads=%u fontFNV=%08x",
    1046: "PDM-WORKER-STREAM PASS submitted=%u txEvents=%u txBytes=%u overflow=%u dmaErrors=%u shortWrites=%u elapsedMs=%u maxGapUs=%u stackHwm=%u mainBursts=%u mainReads=%u mainMaxBusyUs=%u mainMaxLockUs=%u maxReadUs=%u maxLockUs=%u maxWriteUs=%u sourceFNV=%08x mainFNV=%08x runnerHwm=%u",
    1047: "PDM-WORKER-CLEAN idle=%u heapBefore=%u heapAfter=%u",
    1048: "PDM-FONT-BASELINE source=%u bytes=54 fnv=%08x heapBefore=%u heapAfter=%u",
    1049: "PDM-RESIDENT-CLEAN map=%u workerIdle=%u worldIdle=%u baseline=%u immutable=%u rootHeap=%u heapAfter=%u",
    1050: "PDM-WORKSPACE bytes=%u lifetime=case",
    1051: "PDM-BEGIN PASS sourceFrames=%u rate=%u gain=%u gpio=26 slots=2 dmaCount=%u dmaFrames=%u heapBefore=%u heapOpen=%u heapDriver=%u dmaBefore=%u dmaDriver=%u largestDMA=%u driver=legacy-idf44",
    1052: "PDM-CLEAN idle=%u ok=%u heapBefore=%u heapAfter=%u dmaBefore=%u dmaAfter=%u",
    1053: "MISSION-RESOURCE PASS accepted=8 refused=4 rollbackCount=6 restored=1",
    1054: "MISSION-DYNAMIC PASS spawned=12 picked=11 slots=8 legacyUnknown=1 restored=1",
    1055: "MISSION-FINAL PASS map=9 player=exact drops=exact immutable=1 queue=empty checkpoint=none",
    1056: "MISSION-STORAGE PASS map=9 slot=10 namespace=CYDTEST player=exact drops=exact immutable=1 queue=empty removed=1 userIO=0 load=section-only",
    1057: "MISSION-PICKUP-SEED PASS map=9 tile=%u serial=1 picked=0 credits=5 source=synthetic-drop seq=%lu",
    1058: "MISSION-PICKUP-MOVE PASS map=9 step=%u seq=%lu tile=%u picked=1 bsp=0 creditDelta=5 serial=1 taken=1 immutable=1 queue=empty script=exact sound=off",
    1059: "MISSION-CRATE-ARM PASS map=9 sprite=%u tile=%u seq=%lu source=bsp rng=fixture-no-refill weapon=2 bsp=0 dynamic=0",
    1060: "MISSION-CRATE-HIT PASS map=9 sprite=%u seq=%lu tile=%u def=%u transformed=1 bsp=0 dynamic=0 ammoDelta=1 creditDelta=0 rngBytes=3 immutable=1 script=exact",
    1061: "MISSION-CRATE-MOVE PASS map=9 sprite=%u step=%u seq=%lu tile=%u bsp=1 dynamic=0 creditDelta=5 ammoDelta=1 consumed=1 rngBytes=3 immutable=1 script=exact queue=empty",
    1062: "MISSION-SECRET-LIVE-ARM PASS map=1 event=%u tile=%u doors=%u secrets=%u total=6 initial=0 seq=%lu source=filtered-bsp-select",
    1063: "MISSION-SECRET-LIVE PASS map=1 event=%u tile=%u doors=%u found=%u total=6 seq=%lu xpDelta=5 lines=exact script=expected locks=exact pose=exact ammo=exact repeat=exact queue=empty animation=settled immutable=1 fnv=%08lx",
    1064: "LCD-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none",
    1065: "LCD-ROLLOVER PASS frames=1024 batch=2 cached=%u partialBeforeClose=%lu",
    1066: "LCD-ENDURANCE PASS frames=%lu batch=2 tail=%lu partial=%lu force=%lu bytes=%lu invalid=%lu coldFull=1 partialAfter=1 player=exact position=stable immutable=1",
    1067: "LCD-OWNER-BEGIN PASS map=9 session=1 cold=1 source=real-frame audio=not-serviced checkpoint=none",
    1068: "LCD-OWNER-MODAL PASS map=9 frames=%lu invalid=%lu valid=0 world=0 player=exact position=stable",
    1069: "LCD-OWNER-RETURN PASS map=9 frames=4 fullReturn=1 partialAfter=1 forceUnchanged=1 rejectedWorldTap=1 player=exact position=stable immutable=1 queue=empty",
    1070: "ENTRY-STATUS map=%u ready=1 active=0 stage=before-entry",
    1071: "LIVE-SPAWN map=1 tile=%u angle=%u arenaFNV=%08lx source=fixture-secret entry=real checkpoint=none pairTile=%u event=%u doors=%u secrets=%u",
    1072: "LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=fixture-monster entry=real checkpoint=none pairTile=%u monsterSprite=%u",
    1073: "LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=fixture-crate entry=real checkpoint=none pairTile=%u crateSprite=%u",
    1074: "LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=fixture-pair entry=real checkpoint=none pairTile=%u",
    1075: "LIVE-SPAWN map=%u tile=%u angle=%u arenaFNV=%08lx source=header entry=real checkpoint=none",
    1076: "LIVE-RECLAIM map=%u weaponIdle=%u fontIdle=%u heapBefore=%lu afterWeapon=%lu afterFont=%lu",
    1077: "BARREL-RADIUS PASS map=4 root=166 second=182 lamp=156 tile=780 def=135 parm=0 chain=2 rngBytes=8 player=exact topology=exact script=exact lampState=exact removed=exact immutable=1 soundRestored=1 rngRestored=1 route=enemy-origin",
    1078: "LIVE-ACTIVE PASS map=%u session=1 hud=1 resident=1 frameFNV=%08lx playerRollback=1 audio=not-serviced checkpoint=none",
    1079: "LIVE-TURN PASS map=9 step=%u seq=%lu angle=%u frameFNV=%08lx position=stable player=exact immutable=1 queue=empty",
    1080: "PDM-ROUTE BEGIN PASS case=%u map=%u path=%s sourceFrames=%u heapBefore=%u heapPlay=%u",
    1081: "PDM-ROUTE STREAM %s case=%u map=%u frames=%u tx=%u overflow=%u dmaErrors=%u shortWrites=%u sdWaitMiss=%u maxGapUs=%u stackHwm=%u rawPeak=%u musicPeak=%u mixed=%u rejected=%u volume=%u heapBefore=%u heapAfter=%u immutable=1 player=exact listenMs=%u",
    1082: "PDM-ROUTE COLD retained=%u recheck=required",
    1083: "PDM-ROUTE COLD REPLAY PASS baseline=%u after=%u",
    1084: "PDM-ROUTE CLEAN case=%u audioIdle=%u worldIdle=%u memory=%u rootBefore=%u rootAfter=%u retained=%u",
    1085: "PDM-STREAM PASS submitted=%u sourceBytes=%u sourceFNV=%08x txEvents=%u txBytes=%u elapsedMs=%u overflow=%u dmaErrors=%u nonzero=%u min=%d max=%d readUs=%llu prepareUs=%llu writeUs=%llu maxReadUs=%u maxWriteUs=%u drain=%u",
    1086: "PDM-RESIDENT-READY PASS map=%u arenaFNV=%08lx playerFNV=%08lx epoch=%lu heapBefore=%u largest8=%u largestDMA=%u rootHeap=%u resident=1 gameplayService=paused checkpoint=none lease=%s workload=%s fixture=%u stackPolicy=%s",
    1087: "MISSION-RELOAD-ACTIVE PASS map=9 session=1 loading=0 picked=%s bsp=0 player=exact drops=exact pose=exact immutable=1 queue=empty freshFrame=skipped sound=off",
    1088: "MISSION-MONSTER-FINAL PASS map=1 sprite=%u shots=%u total=30 dead=1 repeat=exact immutable=1 script=exact queue=empty visual=%s alive=0 linked=0",
    1089: "PICKUP-BLINK EDGE PASS case=5 item=0 logical=%u phase=%u lit=%u at=%lu dt=%lu mask=%u acks=%u lcd=%lu pending=0 pixels=%s",
    1090: "SCRIPT-GIVEMAP ROLLBACK map=%u event=%u prefix=exact back=%s",
    1091: "SCRIPT-DOCTOR PASS name=%s state=%u hp=%u audioDelta=%lu rng=exact",
    1092: "SCRIPT-DIALOG CASE name=%s map=%u event=%u",
    1093: "SCRIPT-DIALOG PASS name=%s state=%u resource=%u value=%u noteBytes=%u rng=exact",
    1094: "PAK bytes=%lu entries=%lu dataOffset=%lu identity=structural",
    1095: "BSP id=%u path=%s crc=%08lx sourceFNV=%08lx arena=%lu spawn=%u angle=%u",
    1096: "SCRIPT-SOURCE PASS map=%u replay=%u effects=NONE",
    1097: "RUNTIME map=%u replay=%u arenaFNV=%08lx heap8=%lu largest8=%lu",
    1098: "RESIDENT map=%u arenaFNV=%08lx payload=%lu entities=%lu enemies=%lu scriptBytes=%lu session=NOT_STARTED",
    1099: "RESIDENT-ROLLBACK PASS map=%u exactScript=1 snapshot=1 rejectedForeign=1 effects=NONE",
    1100: "SAVE-ISOLATION PASS slot=%u namespace=CYDTEST legacy=disabled preview=1 rename=1 marker=1 userIO=0",
    1101: "AUDIO-SD-GATE PASS core=0 blocked=1 granted=1 outerHeld=1 depthRestored=1 joined=1 gateIdle=1 prefill=1",
    1102: "LOADUI-RGB %s page=%u mode=%s pulse=%u bright=%u bands=%u fastReads=%u rowReads=%u capacity=%u fastSource=ROM referenceSource=SD userIO=0",
    1103: "LOADUI-REGION %s page=%u mode=%s mask=%08lx bands=%u skipped=%u fastSource=ROM referenceSource=SD userIO=0",
    1104: "LOADUI-LEASE %s reads=%u open=0 userIO=0",
}
