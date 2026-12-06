"""Offline four-action variant, derived only from V2 RGB565 artwork."""
import struct

GLYPHS = {
    'J': (7,2,2,2,18,18,12), 'U': (17,17,17,17,17,17,14),
    'N': (17,25,25,21,19,19,17), 'C': (14,17,16,16,16,17,14),
    'T': (31,4,4,4,4,4,4), 'I': (14,4,4,4,4,4,14),
    'O': (14,17,17,17,17,17,14),
}


def compose_death_four_actions(payload):
    if len(payload) != 153600:
        raise ValueError('invalid death background size')
    src = struct.unpack('<76800H', payload)
    dst = list(src)
    # Keep outer hazard frame, three original icons/labels and metal bevels;
    # squeeze only the center horizontally, never the outer edges.
    for left,right,sleft,sright,junction in (
        (16,89,27,138,False), (89,160,138,222,False),
        (160,231,222,296,True), (231,304,222,296,False),
    ):
        for y in range(194,228):
            for x in range(left,right):
                k=x-left
                if k<6:
                    sx=sleft+k
                elif k>=right-left-6:
                    sx=sright-(right-x)
                else:
                    sx=sleft+6+(k-6)*(sright-sleft-12)//(right-left-12)
                sy=y
                # Clean only MENU lettering/icon using original neutral
                # plate's dark textured interior rows.
                if junction and 229<=sx<290 and 205<=y<217:
                    sy=217+(y%2)
                dst[y*320+x]=src[sy*320+sx]
    # New label baked offline; 5x7 lettering with a one-pixel dark shadow.
    for i,c in enumerate('JUNCTION'):
        for row,bits in enumerate(GLYPHS[c]):
            for col in range(5):
                if bits & (16>>col):
                    x=172+i*6+col
                    y=211+row
                    dst[(y+1)*320+x+1]=0x0841
                    dst[y*320+x]=0xf79e
    return struct.pack('<76800H',*dst)
