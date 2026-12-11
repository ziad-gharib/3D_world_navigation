"""Build the project's original, opaque low-poly player as textured OBJ parts.

Run from any directory with Python + Pillow. Runtime only needs the generated
assets, not Python. All parts use Y-up / +Z-forward and joint-local origins.
"""
from pathlib import Path
import math
from PIL import Image, ImageDraw

OUT = Path(__file__).resolve().parents[1] / 'assets/models/player/simple_visitor'
OUT.mkdir(parents=True, exist_ok=True)
SIZE, TILE = 512, 128
names = ['skin', 'face', 'hair', 'shirt', 'shirt_front', 'shirt_back',
         'pants', 'shoe', 'sole', 'cuff']
colors = [(220,161,115), (220,161,115), (58,38,29), (37,154,153),
          (37,154,153), (37,154,153), (48,62,85), (234,226,207),
          (249,245,232), (24,110,119)]
atlas = Image.new('RGB', (SIZE,SIZE), (255,255,255))
draw = ImageDraw.Draw(atlas)
for i, color in enumerate(colors):
    x, y = (i%4)*TILE, (i//4)*TILE
    draw.rectangle((x,y,x+127,y+127),fill=color)
    # Subtle fabric weave: still textured, without noisy skin or alpha holes.
    if names[i] in ('shirt','shirt_front','shirt_back','pants','cuff'):
        shade = tuple(max(0,c-5) for c in color)
        for line in range(8,128,8): draw.line((x+line,y,x+line,y+127),fill=shade)
    if names[i]=='face':
        draw.rounded_rectangle((x+29,y+48,x+41,y+65),radius=5,fill=(37,30,29))
        draw.rounded_rectangle((x+87,y+48,x+99,y+65),radius=5,fill=(37,30,29))
        draw.rectangle((x+32,y+50,x+34,y+53),fill=(255,245,221))
        draw.rectangle((x+90,y+50,x+92,y+53),fill=(255,245,221))
        draw.line((x+26,y+40,x+43,y+37),fill=(85,49,31),width=3)
        draw.line((x+85,y+37,x+102,y+40),fill=(85,49,31),width=3)
        draw.arc((x+47,y+78,x+81,y+99),0,180,fill=(116,57,43),width=3)
    if names[i]=='shirt_front':
        draw.line((x+64,y+10,x+64,y+90),fill=(27,118,127),width=3)
        draw.rounded_rectangle((x+30,y+76,x+98,y+108),radius=8,outline=(23,113,121),width=3)
        draw.rounded_rectangle((x+88,y+30,x+104,y+47),radius=4,fill=(255,191,89))
    if names[i]=='shirt_back':
        draw.arc((x+34,y+7,x+94,y+48),0,180,fill=(24,119,129),width=4)
    if names[i]=='shoe':
        draw.line((x+25,y+92,x+103,y+92),fill=(222,142,66),width=9)
        for yy in (31,45,59): draw.line((x+39,y+yy,x+89,y+yy),fill=(252,249,239),width=5)
atlas.save(OUT/'visitor_atlas.png')
(OUT/'visitor.mtl').write_text('newmtl visitor\nKd 1 1 1\nd 1\nmap_Kd visitor_atlas.png\n')

def unit(v):
    length=math.sqrt(sum(x*x for x in v))
    return tuple(x/length for x in v)

class Part:
    def __init__(self):
        self.lines=['# Original WorldNav3D simple visitor; joint-local coordinates',
                    'mtllib visitor.mtl','usemtl visitor']
        self.count=0

    def box(self, center, size, radius, material, front=None, back=None):
        """Closed rounded box. Faces share identical boundary positions/normals."""
        half=[s/2 for s in size]
        inner=[h-radius for h in half]
        for axis in range(3):
            uaxis,vaxis=[a for a in range(3) if a!=axis]
            for sign in (-1,1):
                tile=front if axis==2 and sign==1 and front else back if axis==2 and sign==-1 and back else material
                ti=names.index(tile); ox=(ti%4)*TILE; oy=(ti//4)*TILE
                indices=[]; positions=[]
                for j in range(4):
                    for i in range(4):
                        p=[0.0]*3; p[axis]=sign*half[axis]
                        p[uaxis]=[-half[uaxis],-inner[uaxis],inner[uaxis],half[uaxis]][i]
                        p[vaxis]=[-half[vaxis],-inner[vaxis],inner[vaxis],half[vaxis]][j]
                        q=[max(-inner[a],min(inner[a],p[a])) for a in range(3)]
                        n=unit([p[a]-q[a] for a in range(3)])
                        pos=[center[a]+q[a]+radius*n[a] for a in range(3)]
                        # Front/back UVs use world Y as vertical, with padding per tile.
                        uu=(p[uaxis]/half[uaxis]+1)/2
                        vv=(p[vaxis]/half[vaxis]+1)/2
                        if axis==2: uu=(p[0]/half[0]+1)/2; vv=(p[1]/half[1]+1)/2
                        tex=((ox+6+uu*115)/SIZE,1-(oy+6+(1-vv)*115)/SIZE)
                        self.lines += ['v '+' '.join(f'{x:.7f}' for x in pos),
                                       'vt '+' '.join(f'{x:.7f}' for x in tex),
                                       'vn '+' '.join(f'{x:.7f}' for x in n)]
                        self.count+=1; indices.append(self.count); positions.append(pos)
                for j in range(3):
                    for i in range(3):
                        a=j*4+i; b=a+1; c=a+5; d=a+4
                        ab=[positions[b][k]-positions[a][k] for k in range(3)]
                        ac=[positions[c][k]-positions[a][k] for k in range(3)]
                        cross=(ab[1]*ac[2]-ab[2]*ac[1],ab[2]*ac[0]-ab[0]*ac[2],ab[0]*ac[1]-ab[1]*ac[0])
                        if cross[axis]*sign<0: b,d=d,b
                        for tri in ((a,b,c),(a,c,d)):
                            self.lines.append('f '+' '.join(f'{indices[k]}/{indices[k]}/{indices[k]}' for k in tri))
        return self

    def save(self,name): (OUT/(name+'.obj')).write_text('\n'.join(self.lines)+'\n')

# Torso and head are local to the player's feet; limbs are local to their joint.
Part().box((0,1.10,0),(.48,.54,.29),.055,'shirt','shirt_front','shirt_back') \
      .box((0,.82,0),(.39,.18,.25),.04,'pants') \
      .box((0,1.385,0),(.16,.13,.16),.035,'skin').save('torso')
Part().box((0,1.58,.005),(.36,.36,.32),.055,'skin','face') \
      .box((0,1.755,-.025),(.38,.12,.33),.035,'hair') \
      .box((0,1.64,-.145),(.35,.23,.07),.025,'hair') \
      .box((-.172,1.65,-.025),(.055,.18,.22),.02,'hair') \
      .box((.172,1.65,-.025),(.055,.18,.22),.02,'hair') \
      .box((-.19,1.56,0),(.07,.10,.10),.025,'skin') \
      .box((.19,1.56,0),(.07,.10,.10),.025,'skin') \
      .box((0,1.55,.172),(.065,.075,.06),.02,'skin').save('head')
Part().box((0,-.125,0),(.185,.31,.20),.045,'shirt').save('upper_arm')
Part().box((0,-.09,0),(.16,.23,.18),.04,'shirt') \
      .box((0,-.20,0),(.165,.07,.185),.02,'cuff') \
      .box((0,-.265,0),(.13,.12,.15),.035,'skin').save('forearm')
Part().box((0,-.16,0),(.18,.38,.22),.04,'pants').save('thigh')
Part().box((0,-.17,0),(.16,.38,.19),.035,'pants').save('shin')
Part().box((0,-.035,.045),(.205,.13,.34),.035,'shoe') \
      .box((0,-.09,.045),(.21,.04,.35),.012,'sole').save('shoe')
print('Generated seven closed OBJ parts and opaque texture atlas:',OUT)
