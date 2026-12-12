"""Strict positional wire decoding. No success decision is made here."""
import re

SPEC = re.compile(r"%(?:0[1-8])?l?[udx]")
ID = re.compile(r"[1-9][0-9]*")

def validate(token, spec):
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
            chunks.extend((re.escape(fmt[p:m.start()]),r"(-?[0-9]+)" if m.group()[-1]!="x" else r"([0-9a-f]+)"))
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
}
