#!/usr/bin/env python3
"""P62: real projector, independent full-width P14 record oracle and hard bounds."""
from pathlib import Path
import ast, subprocess, tempfile

ROOT=Path(__file__).resolve().parents[2]
inc=ROOT/"ESP32/include"
src=ROOT/"ESP32/src/esp_res60_world_preview.c"
p15=(ROOT/"ESP32/test/res60_p15_compact_snapshot_host.py").read_text()
p18=(ROOT/"ESP32/test/res60_p18_local_snapshot_host.py").read_text()
flags=next(ast.literal_eval(n.value) for n in ast.parse(p18).body
           if isinstance(n,ast.Assign) and any(isinstance(t,ast.Name) and t.id=="f" for t in n.targets))
flags=[x for x in flags if not x.startswith("-DDOOMRPG_RES60_P15_COMPACT_SNAPSHOT=")]
cc=["cc","-std=c11","-O2","-Wall","-Wextra","-Werror","-I",str(inc)]
wide=["-DDOOMRPG_RES60_P15_COMPACT_SNAPSHOT=1",
      "-DDOOMRPG_RES60_P17_HEAP_SNAPSHOT=1","-DDOOMRPG_RES60_P18_LOCAL_SNAPSHOT=1",
      "-DDOOMRPG_RES60_P62_WIDE_SNAPSHOT=1"]
h=p15.split('harness=r"""',1)[1].split('"""',1)[0].split("int main(void){",1)[0]
h=h.replace("lines[513]","lines[683]").replace("i>=513U","i>=683U")
h='#include "platform_video_config.h"\n#include "esp_res60_wide_snapshot.h"\n'+h+r"""
int main(void){
    static uint16_t fb[192U*144U+2U];
    EspRes60PreviewStats stats;
    EspRes60PreviewCamera cam={1024,1024,64,36,0x1111,0x2222};
    assert(ESP_RES60_SNAPSHOT_LINE_LIMIT==682U);
    assert(EspRes60Preview_snapshotBegin());
    const void* owner=EspRes60Preview_snapshotAddress();
    assert(owner && EspRes60Preview_snapshotBegin() && owner==EspRes60Preview_snapshotAddress());
    uint32_t rays=0;
    const unsigned counts[]={513,524,676,682};
    for(unsigned n=0;n<4;++n){
        fixture(counts[n]);
        for(unsigned dir=0;dir<4;++dir){
            cam.angle=(uint8_t)(dir*64U);
            compare(&cam,counts[n],&rays);
        }
    }
    cam.angle=0U;
    for(unsigned i=0;i<682U;++i)
        lines[i]=(EspRes60PreviewLine){1536U,0U,1536U,2048U,255U,
           i<681U?ESP_RES60_PREVIEW_SPRITE_SPAN|ESP_RES60_PREVIEW_OCCLUDER_ONLY:0U};
    compare(&cam,682U,&rays);
    assert(EspRes60Preview_render(fb+1,55296U,&cam,682U,readLine,NULL,&stats));
    assert(stats.wedgeCandidates==682U && stats.readerCalls==682U &&
           stats.centerLineIndex==681U);
    /* Both equal-distance ordinary sources above 511: original order wins. */
    lines[600].flags=0U;
    compare(&cam,682U,&rays);
    assert(EspRes60Preview_render(fb+1,55296U,&cam,682U,readLine,NULL,&stats));
    assert(stats.centerLineIndex==600U);
    for(unsigned i=0;i<192U*144U+2U;++i)fb[i]=0x7171U;
    calls=0;
    assert(!EspRes60Preview_render(fb+1,55296U,&cam,683U,readLine,NULL,&stats));
    assert(calls==0);
    lines[681].texture=256U;
    assert(!EspRes60Preview_render(fb+1,55296U,&cam,682U,readLine,NULL,&stats));
    lines[681].texture=255U;
    lines[681].y2=2049U;
    assert(!EspRes60Preview_render(fb+1,55296U,&cam,682U,readLine,NULL,&stats));
    lines[681].y2=2048U;
    corrupt=681;
    assert(!EspRes60Preview_render(fb+1,55296U,&cam,682U,readLine,NULL,&stats));
    corrupt=-1;
    for(unsigned i=0;i<192U*144U+2U;++i)assert(fb[i]==0x7171U);
    /* Old small-map encoding still accepts full 16-bit texture values.
       Compare original tie/winner 512-line path as well. */
    for(unsigned i=0;i<512U;++i)
        lines[i]=(EspRes60PreviewLine){1536U,0U,1536U,2048U,(uint16_t)i,0U};
    compare(&cam,512U,&rays);
    /* Exact byte codec: every coordinate edge and both flags. */
    EspRes60WideLine packed;
    EspRes60PreviewLine input={2048U,2047U,0U,256U,255U,
        ESP_RES60_PREVIEW_SPRITE_SPAN|ESP_RES60_PREVIEW_OCCLUDER_ONLY},output={0};
    uint32_t index=0;
    assert(EspRes60Wide_encode(&packed,681U,&input));
    EspRes60Wide_decode(&packed,&index,&output);
    assert(index==681U && output.x1==input.x1 && output.y1==input.y1 &&
           output.x2==input.x2 && output.y2==input.y2 &&
           output.texture==input.texture && output.flags==input.flags);
    assert(!EspRes60Wide_encode(&packed,682U,&input));
    assert(owner==EspRes60Preview_snapshotAddress());
    EspRes60Preview_snapshotEnd();
    assert(!EspRes60Preview_snapshotAddress());
    puts("RES60-P62 wide 9B real C pixel/UV/ties/canaries 513/524/676/682 PASS; 683/invalid source rejected");
    return 0;
}
"""
with tempfile.TemporaryDirectory(prefix="res60-p62-") as temp:
    d=Path(temp)
    baseline=src.read_text()
    # Oracle uses the original full 16-byte P14 record and index shortlist.
    # Lift only the oracle's test-local bound, never its ray or UV math.
    assert baseline.count("#define RES60_P9_MAX_LINES 512U")==1
    assert baseline.count("if(lineCount>ESP_RES60_SNAPSHOT_LINE_LIMIT) return 0;")==1
    baseline=baseline.replace("#define RES60_P9_MAX_LINES 512U","#define RES60_P9_MAX_LINES 682U")
    baseline=baseline.replace("if(lineCount>ESP_RES60_SNAPSHOT_LINE_LIMIT) return 0;","if(lineCount>682U) return 0;")
    (d/"oracle.c").write_text(baseline)
    (d/"test.c").write_text(h)
    old=d/"old.o";new=d/"new.o";mat=d/"mat.o";exe=d/"test"
    subprocess.run(cc+[x for x in flags if not x.startswith("-DDOOMRPG_RES60_P16_HEAP_TOPOLOGY=")]+["-DDOOMRPG_RES60_P15_COMPACT_SNAPSHOT=0",
        "-DDOOMRPG_RES60_P62_WIDE_SNAPSHOT=0",
        "-DEspRes60Preview_render=EspRes60Preview_renderBaseline",
        "-c",str(d/"oracle.c"),"-o",str(old)],check=True)
    subprocess.run(cc+flags+wide+["-c",str(src),"-o",str(new)],check=True)
    subprocess.run(cc+flags+wide+["-c",str(ROOT/"ESP32/src/esp_res60_wall_material.c"),"-o",str(mat)],check=True)
    subprocess.run(cc+flags+wide+[str(d/"test.c"),str(old),str(new),str(mat),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
