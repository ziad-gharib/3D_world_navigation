"""Give flat prepared materials real surface images and nonconstant UVs.

Run after build_family_hall.py. Source FBX/GLB files and assembled originals
are retained. Only prepared parts used at runtime and Scene 2 OBJ materials
are processed. Positions, normals, faces, source artwork and colors stay intact.
"""
from pathlib import Path
import hashlib
import os
from PIL import Image
from surface_materials import make_surface

ROOT = Path(__file__).resolve().parent.parent
OUTPUT = ROOT / 'assets/textures/surfaces'
OUTPUT.mkdir(parents=True, exist_ok=True)


def palette_bands(image):
    # A palette consists of vertical, single-color strips. Artwork is excluded.
    if image.getcolors(64) is None:
        return []
    width, height = image.size
    for y in range(height):
        for x in range(width):
            if image.getpixel((x, y)) != image.getpixel((x, 0)):
                return []
    bands = []
    start = 0
    for x in range(1, width + 1):
        if x == width or image.getpixel((x, 0)) != image.getpixel((start, 0)):
            bands.append((start / width, x / width, image.getpixel((start, 0))))
            start = x
    return bands


def sample(image, uv):
    x = min(image.width - 1, int((uv[0] % 1.0) * image.width))
    y = min(image.height - 1, int((1.0 - uv[1] % 1.0) * image.height))
    return image.getpixel((x, y))


def prepare(path):
    lines = path.read_text().splitlines()
    vertices = []
    uvs = []
    faces = {}
    current = ''
    material_file = None
    for line in lines:
        if line.startswith('v '):
            vertices.append(tuple(map(float, line.split()[1:4])))
        elif line.startswith('vt '):
            uvs.append(tuple(map(float, line.split()[1:3])))
        elif line.startswith('mtllib '):
            material_file = path.parent / line[7:].strip()
        elif line.startswith('usemtl '):
            current = line[7:].strip()
        elif line.startswith('f '):
            faces.setdefault(current, []).append(line.split()[1:])
    if material_file is None:
        return
    material_lines = material_file.read_text().splitlines()
    maps = {}
    opacity = {}
    for line in material_lines:
        words = line.split()
        if not words:
            continue
        if words[0] == 'newmtl':
            current = words[1]
        elif words[0] == 'map_Kd':
            maps[current] = (material_file.parent / line.split('map_Kd', 1)[1].strip()).resolve()
        elif words[0] == 'd':
            opacity[current] = float(words[1])
    changes = {}
    for name in faces:
        if name not in maps or opacity.get(name, 1) < 0.99:
            continue
        image = Image.open(maps[name]).convert('RGB')
        bands = palette_bands(image)
        texcoords = []
        points = []
        for face in faces[name]:
            for corner in face:
                parts = corner.split('/')
                points.append(vertices[int(parts[0]) - 1])
                texcoords.append(uvs[int(parts[1]) - 1])
        if not bands:
            # Some imported materials use one point of a larger image as a color.
            if len(set(texcoords)) != 1:
                continue
            bands = [(0, 1, sample(image, texcoords[0]))]
        kind = 'metal'
        if path.name == 'candy.obj':
            kind = 'fiber'
        key = repr(bands) + kind
        filename = 'surface_' + hashlib.sha256(key.encode()).hexdigest()[:12] + '.png'
        target = OUTPUT / filename
        if not target.exists():
            atlas = Image.new('RGB', (max(256, len(bands) * 128), 256))
            for left, right, color in bands:
                start = round(left * atlas.width)
                end = round(right * atlas.width)
                atlas.paste(make_surface(color, kind, end - start, atlas.height), (start, 0))
            atlas.save(target)
        minimum = [min(p[axis] for p in points) for axis in range(3)]
        extent = [max(p[axis] for p in points) - minimum[axis] for axis in range(3)]
        changes[name] = (target, bands, minimum, extent, len(bands) == 1)
    if not changes:
        return
    new_uvs = []
    rewritten = []
    current = ''
    for line in lines:
        if line.startswith('usemtl '):
            current = line[7:].strip()
        if not line.startswith('f ') or current not in changes:
            rewritten.append(line)
            continue
        corners = line.split()[1:]
        coords = [uvs[int(c.split('/')[1]) - 1] for c in corners]
        # Preserve the few original nonconstant UV faces and their color layout.
        target, bands, minimum, extent, solid_image = changes[current]
        if len(set(coords)) != 1 and not solid_image:
            rewritten.append(line)
            continue
        u = coords[0][0] % 1.0
        left, right, color = bands[0]
        for band in bands:
            if band[0] <= u < band[1]:
                left, right, color = band
                break
        points = [vertices[int(c.split('/')[0]) - 1] for c in corners]
        a = [points[1][i] - points[0][i] for i in range(3)]
        b = [points[2][i] - points[0][i] for i in range(3)]
        normal = [a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]]
        axis = 0
        for direction in range(1, 3):
            if abs(normal[direction]) > abs(normal[axis]):
                axis = direction
        axes = [i for i in range(3) if i != axis]
        output = []
        for i in range(len(corners)):
            local = []
            for direction in axes:
                local.append((points[i][direction] - minimum[direction]) / max(extent[direction], 0.00001))
            new_uvs.append('vt %.7f %.7f' % (left + (right-left) * (0.04+0.92*local[0]), 0.04+0.92*local[1]))
            parts = corners[i].split('/')
            parts[1] = str(len(uvs) + len(new_uvs))
            output.append('/'.join(parts))
        rewritten.append('f ' + ' '.join(output))
    # Keep original indices valid: all old texture coordinates precede new ones.
    geometry = [line for line in rewritten if line.startswith(('v ', 'vt ', 'vn '))]
    other = [line for line in rewritten if not line.startswith(('v ', 'vt ', 'vn '))]
    path.write_text('\n'.join(geometry + new_uvs + other) + '\n')
    current = ''
    for i in range(len(material_lines)):
        line = material_lines[i].strip()
        if line.startswith('newmtl '):
            current = line[7:].strip()
        elif line.startswith('map_Kd ') and current in changes:
            relative = os.path.relpath(changes[current][0], material_file.parent).replace('\\', '/')
            material_lines[i] = 'map_Kd ' + relative
    material_file.write_text('\n'.join(material_lines) + '\n')
    print(path.relative_to(ROOT), len(changes), 'surface materials')


paths = []
for name in ['shutter', 'shutter_frame']:
    paths.append(ROOT / ('assets/models/scene1/ticket_booth/prepared/' + name + '.obj'))
for name in ['body', 'head', 'candy']:
    paths.append(ROOT / ('assets/models/scene1/cottoncandy_cart/prepared/' + name + '.obj'))
paths.append(ROOT / 'assets/models/scene1/popcorn_cart/prepared/body.obj')
paths.append(ROOT / 'assets/models/scene1/park_entrance/prepared/model.obj')
paths.extend(sorted((ROOT / 'assets/models/scene2').glob('*/*.obj')))
for path in paths:
    prepare(path)
