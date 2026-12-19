"""Music Player case and full 3D assembly (CadQuery).

Run:  pip install cadquery pillow
      python hardware/case.py

Writes hardware/stl (print these), hardware/step and the renders in docs/images.
Units are mm. The layout below is written as you see it from the front:
x = right, y = up, z = depth (0 is the front face). That is a left-handed
system, so place() mirrors every part once before it is exported.
Check your own screen and speaker with a ruler before printing.
"""
import os
import cadquery as cq

HERE = os.path.dirname(os.path.abspath(__file__))
IMAGES = os.path.join(HERE, "..", "docs", "images")

# ---------------- measurements you may need to change ----------------
W, H, D = 150.0, 92.0, 42.0          # outside of the closed case
WALL, RADIUS = 2.4, 10.0
SCREEN_PCB = (86.0, 50.0)            # 2.8" ILI9341 module
SCREEN_HOLES = (76.0, 44.0)          # spacing of its mounting holes
SCREEN_GLASS = 4.0                   # how far the glass sticks out of the board
WINDOW = (58.6, 44.2)                # visible picture
WINDOW_DX = 0.0                      # picture offset from the board centre
SPEAKER_D, SPEAKER_DEPTH = 40.0, 20.0
KNOB_HOLE, BUTTON_HOLE = 7.4, 12.2
ESP = (51.5, 28.4, 1.6)              # 30-pin ESP32 dev board

# ---------------- layout ----------------
SCREEN = (48.5, 46.0)
SPEAKER = (121.0, 66.0)
KNOB = (121.0, 33.5)
BUTTONS = [(110.5, 13.5), (131.5, 13.5)]
POSTS = [(8.5, 8.5), (W - 8.5, 8.5), (8.5, H - 8.5), (W - 8.5, H - 8.5)]
LID_Z = D - WALL
ESP_X, ESP_Y, ESP_Z = WALL + 0.6, 46.0, 30.0


def box(x0, x1, y0, y1, z0, z1):
    return cq.Workplane("XY").box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))


def cyl(p, r, z0, z1):
    return cq.Workplane("XY").circle(r).extrude(z1 - z0).translate((p[0], p[1], z0))


def place(s):
    return s.mirror("YZ").translate((W, 0, 0))


def front():
    s = box(0, W, 0, H, 0, LID_Z).edges("|Z").fillet(RADIUS).faces("<Z").edges().fillet(2.0)
    s = s.cut(box(WALL, W - WALL, WALL, H - WALL, WALL, D).edges("|Z").fillet(RADIUS - WALL))
    for p in POSTS:
        s = s.union(cyl(p, 3.6, WALL - 0.5, LID_Z)).cut(cyl(p, 1.25, LID_Z - 12, D))
    # screen: window with sloped edges, and four pegs to screw the board to
    cx, cy = SCREEN[0] + WINDOW_DX, SCREEN[1]
    s = s.cut(cq.Workplane("XY", origin=(cx, cy, -0.01)).rect(WINDOW[0] + 3, WINDOW[1] + 3)
              .workplane(offset=WALL + 0.02).rect(*WINDOW).loft(combine=True))
    for sx in (-1, 1):
        for sy in (-1, 1):
            p = (SCREEN[0] + sx * SCREEN_HOLES[0] / 2, SCREEN[1] + sy * SCREEN_HOLES[1] / 2)
            s = s.union(cyl(p, 2.9, WALL - 0.5, WALL + SCREEN_GLASS)).cut(cyl(p, 1.25, 1.0, WALL + SCREEN_GLASS + 1))
    # speaker: ring to glue it into, and a grille
    ring = cyl(SPEAKER, SPEAKER_D / 2 + 2, WALL - 0.5, WALL + 6).cut(cyl(SPEAKER, SPEAKER_D / 2 + 0.3, WALL - 1, D))
    s = s.union(ring)
    for i in range(-5, 6):
        for j in range(-5, 6):
            dx, dy = i * 3.4, j * 3.4
            if dx * dx + dy * dy <= 16.5 ** 2:
                s = s.cut(cyl((SPEAKER[0] + dx, SPEAKER[1] + dy), 1.1, -1, WALL + 1))
    s = s.cut(cyl(KNOB, KNOB_HOLE / 2, -1, WALL + 1))
    for p in BUTTONS:
        s = s.cut(cyl(p, BUTTON_HOLE / 2, -1, WALL + 1))
    # USB opening, lined up with the board
    return s.cut(box(-1, WALL + 1, ESP_Y - 6.5, ESP_Y + 6.5, ESP_Z - 1.2, ESP_Z + 7))


def back():
    s = box(0, W, 0, H, LID_Z, D).edges("|Z").fillet(RADIUS).faces(">Z").edges().fillet(1.2)
    for p in POSTS:
        s = s.cut(cyl(p, 1.7, LID_Z - 1, D + 1)).cut(cyl(p, 3.2, D - 1.2, D + 1))
    # four snap clips that hold the ESP32 by its corners, clear of the pins
    for side in (-1, 1):
        for x0, x1 in ((3.4, 9.4), (48.8, 54.8)):
            y = ESP_Y + side * (ESP[1] / 2 + 0.55)
            s = s.union(box(x0, x1, y - 1.35, y + 1.35, ESP_Z - 1.4, LID_Z + 0.5))
    s = s.cut(box(0, 60, ESP_Y - ESP[1] / 2 - 0.2, ESP_Y + ESP[1] / 2 + 0.2, ESP_Z - 0.2, ESP_Z + ESP[2] + 0.2))
    for i in range(6):  # air slots, also let the speaker breathe
        s = s.cut(box(106 + i * 6, 108.4 + i * 6, 52, 80, LID_Z - 1, D + 1))
    return s


# ---------------- simplified electronics, typical sizes ----------------
def electronics():
    """(name, shape, colour) for every part, already in place."""
    parts = []
    add = lambda n, s, c: parts.append((n, s, c))
    sx, sy = SCREEN
    z = WALL + SCREEN_GLASS
    pw, ph = SCREEN_PCB
    pcb = box(sx - pw / 2, sx + pw / 2, sy - ph / 2, sy + ph / 2, z, z + 1.6)
    for ix in (-1, 1):
        for iy in (-1, 1):
            pcb = pcb.cut(cyl((sx + ix * SCREEN_HOLES[0] / 2, sy + iy * SCREEN_HOLES[1] / 2), 1.6, z - 1, z + 3))
    add("screen_board", pcb, (0.65, 0.13, 0.12))
    add("screen_glass", box(sx - 34.6, sx + 34.6, sy - 24.8, sy + 24.8, WALL + 0.05, z).cut(
        cq.Workplane("XY").pushPoints([(sx + i * 38, sy + j * 22) for i in (-1, 1) for j in (-1, 1)]).circle(3.1).extrude(20)), (0.07, 0.07, 0.08))
    add("screen_pins", box(sx + pw / 2 - 3.5, sx + pw / 2 - 1, sy - 17.8, sy + 17.8, z + 1.6, z + 4.1), (0.1, 0.1, 0.1))

    x0, y0 = ESP_X, ESP_Y - ESP[1] / 2
    add("esp32_board", box(x0, x0 + ESP[0], y0, y0 + ESP[1], ESP_Z, ESP_Z + ESP[2]), (0.1, 0.1, 0.13))
    top = ESP_Z + ESP[2]
    add("esp32_module", box(x0 + 25, x0 + 43, ESP_Y - 8, ESP_Y + 8, top + 0.8, top + 3.1), (0.78, 0.79, 0.8))
    add("esp32_antenna", box(x0 + 25, x0 + 50.5, ESP_Y - 9, ESP_Y + 9, top, top + 0.8), (0.12, 0.12, 0.14))
    add("esp32_usb", box(x0 - 0.5, x0 + 6.8, ESP_Y - 4.5, ESP_Y + 4.5, top, top + 3.2), (0.7, 0.7, 0.72))
    for yy in (y0 + 0.3, y0 + ESP[1] - 2.84):
        add("esp32_header", box(x0 + 7, x0 + 45.1, yy, yy + 2.54, ESP_Z - 2.5, ESP_Z), (0.1, 0.1, 0.1))
        pins = None
        for i in range(15):
            p = box(x0 + 7.95 + i * 2.54, x0 + 8.59 + i * 2.54, yy + 0.95, yy + 1.59, ESP_Z - 8.5, ESP_Z - 2.5)
            pins = p if pins is None else pins.add(p)
        add("esp32_pins", pins, (0.83, 0.68, 0.25))

    add("amp_board", box(80, 99, 37, 55, LID_Z - 1.6, LID_Z), (0.15, 0.2, 0.55))
    add("amp_chip", box(88, 91, 44.5, 47.5, LID_Z - 2.5, LID_Z - 1.6), (0.08, 0.08, 0.08))
    add("amp_terminal", box(81, 91, 37.5, 43.5, LID_Z - 10, LID_Z - 1.6), (0.2, 0.5, 0.25))

    r = SPEAKER_D / 2
    cone = cyl(SPEAKER, r, WALL, WALL + 4).union(cyl(SPEAKER, r * 0.72, WALL + 4, WALL + 11))
    add("speaker", cone, (0.16, 0.16, 0.18))
    add("speaker_magnet", cyl(SPEAKER, r * 0.6, WALL + 11, WALL + SPEAKER_DEPTH), (0.55, 0.56, 0.58))

    kx, ky = KNOB
    add("encoder_body", box(kx - 6.2, kx + 6.2, ky - 6, ky + 6, WALL, WALL + 6.5), (0.6, 0.62, 0.65))
    add("encoder_thread", cyl(KNOB, 3.4, -4.6, WALL), (0.7, 0.7, 0.72))
    add("encoder_board", box(kx - 13, kx + 13, ky - 9.5, ky + 9.5, WALL + 6.5, WALL + 8.1), (0.1, 0.1, 0.12))
    add("knob", cyl(KNOB, 9, -17, -0.8).faces("<Z").edges().fillet(1.2).cut(cyl(KNOB, 3.6, -5, 0))
        .cut(box(kx - 0.8, kx + 0.8, ky + 2, ky + 8.2, -18, -16.2)), (0.95, 0.9, 0.8))
    for p in BUTTONS:
        add("button_cap", cyl(p, 4.8, -5.5, -2), (0.95, 0.9, 0.8))
        add("button_ring", cyl(p, 7, -2, 0), (0.13, 0.13, 0.14))
        add("button_body", cyl(p, 5.9, 0, WALL + 14), (0.13, 0.13, 0.14))
        add("button_nut", cyl(p, 7.6, WALL, WALL + 2.5).cut(cyl(p, 6, 0, 20)), (0.7, 0.7, 0.72))
    return parts


def check(parts):
    """Make sure nothing overlaps. Returns the list of problems."""
    vals = [(n, s.val() if s.solids().size() == 1 else cq.Compound.makeCompound(s.solids().vals())) for n, s, _ in parts]
    bad = []
    for i in range(len(vals)):
        for j in range(i + 1, len(vals)):
            a, b = vals[i][1].BoundingBox(), vals[j][1].BoundingBox()
            if a.xmin >= b.xmax or b.xmin >= a.xmax or a.ymin >= b.ymax or b.ymin >= a.ymax or a.zmin >= b.zmax or b.zmin >= a.zmax:
                continue
            v = vals[i][1].intersect(vals[j][1]).Volume()
            if v > 0.5:
                bad.append(f"{vals[i][0]} / {vals[j][0]}: {v:.1f} mm3")
    return bad


# ---------------- renders ----------------
def render(parts, out, eye, offsets=None, size=(1500, 1000), target=(W / 2, H / 2, 10), zoom=1.0):
    import vtk
    ren = vtk.vtkRenderer()
    ren.SetBackground(0.93, 0.89, 0.82)
    for name, shape, colour in parts:
        dz = (offsets or {}).get(name.split("_")[0], 0)
        pts, polys = vtk.vtkPoints(), vtk.vtkCellArray()
        for s in shape.solids().vals():
            verts, tris = s.tessellate(0.1, 0.25)
            base = pts.GetNumberOfPoints()
            for v in verts:
                pts.InsertNextPoint(v.x, v.y, v.z + dz)
            for t in tris:
                polys.InsertNextCell(3, [base + k for k in t])
        pd = vtk.vtkPolyData(); pd.SetPoints(pts); pd.SetPolys(polys)
        nm = vtk.vtkPolyDataNormals(); nm.SetInputData(pd); nm.SplittingOn(); nm.SetFeatureAngle(35); nm.ConsistencyOff()
        mp = vtk.vtkPolyDataMapper(); mp.SetInputConnection(nm.GetOutputPort())
        a = vtk.vtkActor(); a.SetMapper(mp); a.GetProperty().SetColor(*colour)
        a.GetProperty().SetAmbient(0.42); a.GetProperty().SetDiffuse(0.62); a.GetProperty().SetSpecular(0.12)
        ren.AddActor(a)
    # the picture on the screen
    shot = os.path.join(IMAGES, "screen-playing.png")
    if os.path.exists(shot):
        dz = (offsets or {}).get("screen", 0)
        pl = vtk.vtkPlaneSource(); x, y = SCREEN; z = WALL + 0.02 + dz
        x = W - x  # placed parts are mirrored, see place()
        pl.SetOrigin(x + 28.8, y - 21.6, z); pl.SetPoint1(x - 28.8, y - 21.6, z); pl.SetPoint2(x + 28.8, y + 21.6, z)
        rd = vtk.vtkPNGReader(); rd.SetFileName(shot)
        tx = vtk.vtkTexture(); tx.SetInputConnection(rd.GetOutputPort())
        mp = vtk.vtkPolyDataMapper(); mp.SetInputConnection(pl.GetOutputPort())
        a = vtk.vtkActor(); a.SetMapper(mp); a.SetTexture(tx); a.GetProperty().LightingOff()
        ren.AddActor(a)
    cam = ren.GetActiveCamera(); cam.SetPosition(*eye); cam.SetFocalPoint(*target); cam.SetViewUp(0, 1, 0); cam.SetViewAngle(24)
    ren.ResetCamera(); cam.Zoom(1.45 * zoom); ren.ResetCameraClippingRange()
    win = vtk.vtkRenderWindow(); win.SetOffScreenRendering(1); win.SetMultiSamples(8); win.SetSize(*size); win.AddRenderer(ren); win.Render()
    grab = vtk.vtkWindowToImageFilter(); grab.SetInput(win); grab.ReadFrontBufferOff()
    wr = vtk.vtkPNGWriter(); wr.SetFileName(os.path.join(IMAGES, out)); wr.SetInputConnection(grab.GetOutputPort()); wr.Write()
    print("rendered", out)


if __name__ == "__main__":
    red, cream = (0.75, 0.35, 0.23), (0.94, 0.88, 0.78)
    parts = [(n, place(s), c) for n, s, c in [("front", front(), red), ("back", back(), cream)] + electronics()]
    f, b = parts[0][1], parts[1][1]
    problems = check(parts)
    print("overlaps:", problems or "none")
    print("filament if solid: %.0f g" % ((f.val().Volume() + b.val().Volume()) * 0.00124))
    print("case pieces are single solids:", f.solids().size() == 1, b.solids().size() == 1)

    for d in ("stl", "step"):
        os.makedirs(os.path.join(HERE, d), exist_ok=True)
    cq.exporters.export(f, os.path.join(HERE, "stl", "case_front.stl"), tolerance=0.05)
    cq.exporters.export(b.rotate((0, 0, 0), (1, 0, 0), 180), os.path.join(HERE, "stl", "case_back.stl"), tolerance=0.05)
    cq.exporters.export(f, os.path.join(HERE, "step", "case_front.step"))
    cq.exporters.export(b, os.path.join(HERE, "step", "case_back.step"))
    asm = cq.Assembly(name="music_player")
    for i, (n, s, c) in enumerate(parts):
        asm.add(s, name=f"{n}_{i}", color=cq.Color(*c))
    asm.export(os.path.join(HERE, "step", "music_player_assembly.step"))

    render(parts, "render-front.png", (-60, 190, -420))
    render(parts, "render-exploded.png", (520, 230, -300), {"knob": -125, "front": -85, "button": -85, "encoder": -40, "speaker": -30,
           "screen": -5, "esp32": 45, "amp": 60, "back": 110}, size=(1700, 1000))
    render([p for p in parts if p[0] != "back"], "render-inside.png", (200, 200, 420))
