# GAME-COMPLETE-SCRIPT P3e — resident GOTO LCD witness (candidate)

P3d hardware PASS in MILESTONE_GAME_COMPLETE_SCRIPT_P3D_CYD_PASS.md. Same branch/PR #496; main unchanged. Preserve all earlier campaigns. P3e is a bounded real-session renderer integration probe, not general script execution: reuse P2 resident lifecycle and session prime for Sector7 and Reactor. No synthetic spawn override on fresh-map admission failure.

After P3d PASS, independently stage original GOTO operands on the real settled player/dispatcher, render actual LCD using the dynamic-line ambient facade, classify target ENTER with tile event gate/current script state/actual player keys/frozen native filter, roll back pose, render the original pose again. The sole adjacent source pair Sector7 global86/87 is coalesced before publication (no frame for canceled destination). Expect 60 raw operands, 59 presented destinations (14/45), three target event descriptors per map, at least one changed viewport per map. Each case takes three actual LCD presentations (before/destination/restored). Snapshot player/script and check world FNVs/RNG unchanged; ambient preview intentionally suppresses automap/activation publication. Compare exact pose and orientation owners, not unconditional time-dependent pixel parity. No turn, pickup, arrival execution, source EXIT, normal MOVE or synthetic effects. Real GOTO interpreter routing, WAIT choreography, arrival side effects and portal remain pending.

Use same test config, Junction slot01 spare SD, automatic P1/P2/P3c/P3d/P3e. Input blocked during test; one case per loop; 20s session-prime deadline; failure parks after best-effort reset. No save writes. Terminal cleanup and stable ALIVE heap required. Expected:
[GC-SCRIPT-P3E] PASS map=8 raw=15 destinations=14 replaced=1 targetEvents=3 ...
[GC-SCRIPT-P3E] PASS map=12 raw=45 destinations=45 replaced=0 targetEvents=3 ...
[GC-SCRIPT-P3E] SUMMARY PASS maps=2/2 reason=all-original-destinations ...
CI and CYD pending; no local build claimed. Fresh admission, original destination geometry, real LCD/owner invariants must be proven, not assumed.

Exact target event IDs from the independent original corpus: Sector7 0/65/1, Reactor 30/37/2, every other destination no descriptor. Arrival masks 0x8000040f/0x1000040f respectively. Fail summary includes scan cursor and completed counts. This checks native filtering against the real current fresh fixture state, not the dynamically evolving source cutscene.
