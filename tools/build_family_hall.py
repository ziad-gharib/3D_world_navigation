"""Build the simple box geometry used by Scene 1's family entertainment hall.

Run from the repository root after downloading the two credited diffuse images.
The imported rides, windows and door are not changed by this script.
"""
from pathlib import Path
import json
from PIL import Image, ImageDraw, ImageFont, ImageStat

ROOT = Path(__file__).resolve().parent.parent
FOLDER = ROOT / 'assets/models/scene1/family_hall'
TEXTURES = ROOT / 'assets/textures/scene1/family_hall'
FOLDER.mkdir(parents=True, exist_ok=True)
TEXTURES.mkdir(parents=True, exist_ok=True)
colors = {'ivory': (232, 222, 201), 'forest': (35, 69, 50),
          'navy': (27, 48, 62), 'brass': (175, 139, 76),
          'burgundy': (109, 37, 46), 'light': (255, 243, 212)}
palette = Image.new('RGB', (192, 32))
for index, color in enumerate(colors.values()):
    palette.paste(color, (index*32, 0, index*32+32, 32))
palette.save(TEXTURES / 'hall_palette.png')

# Keep the downloaded diffuse unchanged; make a warm painted finish from its grain.
plaster = Image.open(TEXTURES / 'white_plaster_02_diff_2k.jpg').convert('L')
average = ImageStat.Stat(plaster).mean[0]
channels = []
for base in (240, 230, 210):
    channels.append(plaster.point([round(max(0, min(255, base+(value-average)*0.12))) for value in range(256)]))
Image.merge('RGB', channels).save(TEXTURES / 'ivory_plaster.png')

panels = Image.new('RGB', (256, 256), colors['forest'])
drawing = ImageDraw.Draw(panels)
for x in range(0, 256, 32):
    drawing.line((x, 0, x, 255), fill=(23, 49, 35), width=2)
    drawing.line((x+3, 0, x+3, 255), fill=(47, 81, 59), width=1)
panels.save(TEXTURES / 'green_panel.png')

sky = Image.new('RGB', (32, 128))
for y in range(128):
    weight = y / 127
    color = tuple(round(a*(1-weight)+b*weight) for a, b in zip((190, 209, 216), (231, 226, 211)))
    ImageDraw.Draw(sky).line((0, y, 31, y), fill=color)
sky.save(TEXTURES / 'window_daylight.png')

sign = Image.new('RGB', (1024, 256), colors['navy'])
drawing = ImageDraw.Draw(sign)
drawing.rectangle((8, 8, 1015, 247), outline=colors['brass'], width=12)
font_path = Path('C:/Windows/Fonts/georgiab.ttf')
font = ImageFont.truetype(str(font_path), 150)
bounds = drawing.textbbox((0, 0), 'ARCADE', font=font)
drawing.text(((1024-bounds[2]+bounds[0])/2, (256-bounds[3]+bounds[1])/2-bounds[1]),
             'ARCADE', font=font, fill=(249, 231, 181))
sign.save(TEXTURES / 'arcade_sign.png')

faces = [((0,0,1), [(-1,-1,1),(1,-1,1),(1,1,1),(-1,1,1)]),
         ((0,0,-1), [(1,-1,-1),(-1,-1,-1),(-1,1,-1),(1,1,-1)]),
         ((-1,0,0), [(-1,-1,-1),(-1,-1,1),(-1,1,1),(-1,1,-1)]),
         ((1,0,0), [(1,-1,1),(1,-1,-1),(1,1,-1),(1,1,1)]),
         ((0,1,0), [(-1,1,1),(1,1,1),(1,1,-1),(-1,1,-1)]),
         ((0,-1,0), [(-1,-1,-1),(1,-1,-1),(1,-1,1),(-1,-1,1)])]
materials = {}
for index, name in enumerate(colors):
    materials[name] = ('hall_palette.png', (index+.5)/6)
materials['plaster'] = ('ivory_plaster.png', None)
materials['panel'] = ('green_panel.png', None)
materials['sign'] = ('arcade_sign.png', None)
materials['daylight'] = ('window_daylight.png', None)
manifest = {}

def write_model(name, boxes, quads=None):
    lines = ['# Project-authored family hall; metres, Y up.', 'mtllib '+name+'.mtl']
    offset = 1
    used = []
    for material, center, size in boxes:
        if material not in used: used.append(material)
        lines.append('usemtl '+material)
        for normal, corners in faces:
            points = []
            for corner in corners:
                p = [center[axis]+corner[axis]*size[axis]/2 for axis in range(3)]
                points.append(p)
                lines.append('v %.7f %.7f %.7f'%tuple(p))
            for p in points:
                if materials[material][1] is not None:
                    uv = (materials[material][1], .5)
                elif normal[1] != 0:
                    uv = (p[0]/2, p[2]/2)
                elif normal[0] != 0:
                    uv = (p[2]/2, p[1]/2)
                else:
                    uv = (p[0]/2, p[1]/2)
                lines.append('vt %.7f %.7f'%uv)
            for corner in corners: lines.append('vn %d %d %d'%normal)
            for triangle in [(0,1,2),(0,2,3)]:
                lines.append('f '+' '.join('%d/%d/%d'%((offset+i,)*3) for i in triangle))
            offset += 4
    if quads:
        for material, points in quads:
            if material not in used: used.append(material)
            lines.append('usemtl '+material)
            for p in points: lines.append('v %.7f %.7f %.7f'%tuple(p))
            for u,v in [(0,0),(1,0),(1,1),(0,1)]: lines.append('vt %d %d'%(u,v))
            for p in points: lines.append('vn 0 0 1')
            for triangle in [(0,1,2),(0,2,3)]:
                lines.append('f '+' '.join('%d/%d/%d'%((offset+i,)*3) for i in triangle))
            offset += 4
    (FOLDER/(name+'.obj')).write_text('\n'.join(lines)+'\n')
    mtl = []
    for material in used:
        mtl.extend(['newmtl '+material, 'Kd 1 1 1'])
        if material == 'light': mtl.append('Ke 0.8 0.75 0.62')
        if material == 'daylight': mtl.append('Ke 0.45 0.45 0.45')
        mtl.append('map_Kd ../../../textures/scene1/family_hall/'+materials[material][0])
        mtl.append('')
    (FOLDER/(name+'.mtl')).write_text('\n'.join(mtl))
    manifest[name] = {'boxes': len(boxes), 'triangles': len(boxes)*12+(len(quads)*2 if quads else 0)}

# Walls retain actual openings for the imported door and both imported windows.
walls = [('plaster', (-5.8,4,-12), (12.6,8,.2)),
         ('plaster', (7.3,4,-12), (9.6,8,.2)),
         ('plaster', (1.5,6.0625,-12), (2,3.875,.2)),
         ('plaster', (0,4,12), (24.2,8,.2))]
for side in [-1,1]:
    walls.extend([('plaster',(side*12,4,6.115),(.2,8,11.97)),
                  ('plaster',(side*12,4,-8.115),(.2,8,7.97)),
                  ('plaster',(side*12,1.30,-2),(.2,2.60,4.26)),
                  ('plaster',(side*12,7.055,-2),(.2,1.89,4.26))])
write_model('walls', walls)
write_model('ceiling', [('plaster',(0,8.10,0),(24.2,.2,24.2))])

panels = []
for side in [-1,1]:
    panels.extend([('panel',(side*11.86,.80,0),(.08,1.6,23.8)),
                   ('navy',(side*11.80,.12,0),(.12,.24,23.8)),
                   ('ivory',(side*11.80,1.64,0),(.12,.10,23.8)),
                   ('brass',(side*11.74,1.73,0),(.035,.025,23.8))])
for x,width in [(-5.8,12.6),(7.3,9.6)]:
    panels.extend([('panel',(x,.80,-11.86),(width,1.6,.08)),
                   ('navy',(x,.12,-11.80),(width,.24,.12)),
                   ('ivory',(x,1.64,-11.80),(width,.10,.12)),
                   ('brass',(x,1.73,-11.74),(width,.025,.035))])
panels.extend([('panel',(0,.80,11.86),(23.8,1.6,.08)),
               ('navy',(0,.12,11.80),(23.8,.24,.12)),
               ('ivory',(0,1.64,11.80),(23.8,.1,.12))])
write_model('wall_panels', panels)

structure = []
for side in [-1,1]:
    for z in [-9,0,9]:
        structure.extend([('plaster',(side*11.45,4,z),(.58,8,.58)),
                          ('forest',(side*11.45,.83,z),(.64,1.66,.64)),
                          ('brass',(side*11.45,1.70,z),(.66,.06,.66)),
                          ('ivory',(side*11.45,.14,z),(.76,.28,.76))])
for x in [-3.5,3.5]:
    for z in [-11.45,11.45]:
        structure.extend([('plaster',(x,4,z),(.60,8,.60)),
                          ('forest',(x,.83,z),(.66,1.66,.66)),
                          ('brass',(x,1.70,z),(.68,.06,.68))])
for z in [-9,0,9]: structure.append(('plaster',(0,7.67,z),(24,.42,.35)))
for x in [-3.5,3.5]: structure.append(('plaster',(x,7.81,0),(.32,.3,24)))
write_model('columns_beams', structure)

lights = []
for x in [-7,0,7]:
    for z in [-6,1.5,8]:
        lights.extend([('brass',(x,7.74,z),(.1,.30,.1)),
                       ('navy',(x,7.53,z),(1.9,.16,.95)),
                       ('brass',(x,7.45,z),(1.94,.035,.99)),
                       ('light',(x,7.42,z),(1.76,.03,.81))])
write_model('ceiling_lights', lights)

trim = []
for side in [-1,1]: trim.append(('brass',(side*11.55,.009,0),(.18,.012,23.3)))
write_model('floor_borders', trim)

sign_boxes = [('brass',(1.5,4.85,-11.79),(3.74,.91,.14)),
              ('navy',(1.5,4.85,-11.70),(3.60,.79,.08)),
              ('ivory',(.35,2.08,-11.77),(.18,4.16,.22)),
              ('ivory',(2.65,2.08,-11.77),(.18,4.16,.22)),
              ('brass',(1.5,4.2,-11.76),(2.50,.12,.25))]
write_model('arcade_entry', sign_boxes, [('sign',[(-.24,4.49,-11.65),(3.24,4.49,-11.65),(3.24,5.21,-11.65),(-.24,5.21,-11.65)])])
write_model('daylight', [], [('daylight',[(-.5,-.5,0),(.5,-.5,0),(.5,.5,0),(-.5,.5,0)])])

# Retain the existing low fence's design, enlarged around the ride area.
fence = []
def post(x,z):
    fence.extend([('forest',(x,.56,z),(.14,1.12,.14)),
                  ('brass',(x,1.135,z),(.17,.03,.17))])
for side in [-1,1]:
    x = side*10.35
    fence.extend([('forest',(x,.18,-.9),(.10,.08,18.8)),
                  ('forest',(x,.92,-.9),(.10,.08,18.8)),
                  ('brass',(x,1.01,-.9),(.14,.055,18.8))])
    for z in [-10.3,-6.54,-2.78,.98,4.74,8.5]: post(x,z)
    for i in range(72): fence.append(('ivory',(x,.56,-10.05+i*.25),(.065,.7,.065)))
    center = side*6.475
    fence.extend([('forest',(center,.18,8.5),(7.75,.08,.10)),
                  ('forest',(center,.92,8.5),(7.75,.08,.10)),
                  ('brass',(center,1.01,8.5),(7.75,.055,.14))])
    post(side*2.6,8.5)
    post(side*6.475,8.5)
    for i in range(29): fence.append(('ivory',(side*(2.9+i*.25),.56,8.5),(.065,.7,.065)))
write_model('fence', fence)

(FOLDER/'geometry.json').write_text(json.dumps({'hall_dimensions':[24,8,24], 'models':manifest},indent=2)+'\n')
print('Family hall geometry:', sum(m['triangles'] for m in manifest.values()), 'triangles')
