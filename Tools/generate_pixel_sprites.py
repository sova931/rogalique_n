"""Original fixed-grid pixel sprites matching the game's 48x63 character sheet.

All pixels below are drawn at native resolution; no third-party artwork is copied.
Run from anywhere with Pillow installed to regenerate the bundled PNG resources.
"""
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1] / "XYZRoguelike" / "Resources"
MAPS = ROOT / "TextureMaps"
TEXTURES = ROOT / "Textures"
MAPS.mkdir(parents=True, exist_ok=True)
TEXTURES.mkdir(parents=True, exist_ok=True)


def fighter(kind, frame):
    im = Image.new("RGBA", (48, 63))
    d = ImageDraw.Draw(im)
    phase = (frame % 4)
    walk = (-2, 0, 2, 0)[phase]
    arm = (0, -1, 0, 1)[phase]
    bounce = (0, 1, 0, 1)[phase]
    if kind == "warrior":
        outline, shadow, mid, light = "#19202a", "#394556", "#607183", "#a8b8c2"
        cloth, accent, skin = "#2a5262", "#c49648", "#e8b27a"
    elif kind == "raider":
        outline, shadow, mid, light = "#27191f", "#512c32", "#9b4b48", "#cb7970"
        cloth, accent, skin = "#71333c", "#c5a467", "#b88a69"
    else:
        outline, shadow, mid, light = "#121e2c", "#263e52", "#466c7c", "#88aab1"
        cloth, accent, skin = "#31485f", "#61b8b4", "#c29a78"
    # One-pixel shadow and boots follow alternating walking leg positions.
    d.ellipse((13, 55, 35, 59), fill="#14141a88")
    d.polygon([(16, 36-bounce), (21, 38-bounce), (22+walk, 54),
               (16+walk, 55), (14, 47)], fill=outline)
    d.polygon([(27, 38-bounce), (33, 36-bounce), (34-walk, 55),
               (28-walk, 55), (25, 47)], fill=outline)
    d.rectangle((16+walk, 48, 21+walk, 55), fill=shadow)
    d.rectangle((28-walk, 48, 33-walk, 55), fill=shadow)
    d.rectangle((15+walk, 53, 22+walk, 57), fill=outline)
    d.rectangle((27-walk, 53, 34-walk, 57), fill=outline)
    d.line([(17+walk, 53), (20+walk, 53)], fill=light)
    d.line([(29-walk, 53), (32-walk, 53)], fill=light)
    # Cape / tunic silhouette and collar.
    d.polygon([(16, 21-bounce), (32, 21-bounce), (36, 40),
               (32, 48), (24, 44), (15, 49), (12, 42)], fill=outline)
    d.polygon([(17, 24-bounce), (31, 24-bounce), (33, 40),
               (26, 44), (17, 42)], fill=cloth)
    d.polygon([(18, 26-bounce), (31, 26-bounce), (29, 37),
               (21, 40), (17, 37)], fill=shadow)
    d.rectangle((18, 27-bounce, 29, 37-bounce), fill=mid)
    d.polygon([(20, 28-bounce), (27, 28-bounce), (25, 36-bounce),
               (18, 36-bounce)], fill=light if kind == "warrior" else cloth)
    d.line([(18, 39), (31, 39)], fill=outline, width=3)
    d.rectangle((22, 38, 27, 41), fill=accent)
    d.rectangle((23, 39, 26, 40), fill=outline)
    # Arms and distinct silhouette: plate warrior, bare raider, hooded scout.
    for x, side in ((12, -1), (31, 1)):
        if kind == "warrior" and side > 0:
            # The right arm is a separate pivoted sprite, drawn with the weapon.
            continue
        ax = x + (arm if side < 0 else -arm)
        d.polygon([(ax+1, 22-bounce), (ax+6, 23-bounce), (ax+7, 31),
                   (ax+4, 40), (ax, 39), (ax-1, 31)], fill=outline)
        d.rectangle((ax+1, 27-bounce, ax+5, 36), fill=mid)
        d.line([(ax+1, 29), (ax+5, 29)], fill=light)
        d.rectangle((ax+1, 37, ax+5, 40), fill=skin)
    # Head, eyes, and headgear.
    d.rectangle((18, 11-bounce, 30, 24-bounce), fill=outline)
    d.rectangle((20, 13-bounce, 28, 23-bounce), fill=skin)
    d.line([(21, 17-bounce), (23, 17-bounce)], fill=outline)
    d.line([(26, 17-bounce), (28, 17-bounce)], fill=outline)
    if kind == "warrior":
        d.polygon([(17, 17-bounce), (17, 11-bounce), (20, 7-bounce),
                   (28, 7-bounce), (32, 12-bounce), (31, 18-bounce),
                   (28, 16-bounce), (28, 13-bounce), (20, 13-bounce),
                   (20, 18-bounce)], fill=shadow)
        d.line([(20, 9-bounce), (28, 9-bounce), (31, 13-bounce)], fill=light, width=2)
        d.rectangle((17, 16-bounce, 31, 19-bounce), fill=mid)
        d.rectangle((21, 15-bounce, 27, 16-bounce), fill=outline)
        d.line([(17, 20), (31, 20)], fill=accent)
        d.rectangle((23, 27, 25, 37), fill=accent)
    elif kind == "raider":
        d.polygon([(15, 17-bounce), (17, 10-bounce), (23, 7-bounce),
                   (30, 9-bounce), (33, 16-bounce), (30, 22-bounce),
                   (28, 15-bounce), (21, 13-bounce), (18, 22-bounce)], fill=cloth)
        d.line([(17, 11-bounce), (22, 9-bounce), (29, 11-bounce)], fill=light)
        d.line([(21, 22), (28, 22)], fill=shadow, width=2)
        d.polygon([(14, 28), (12, 31), (10, 38), (13, 40),
                   (18, 32)], fill=accent)
    else:
        d.polygon([(15, 20-bounce), (16, 12-bounce), (21, 7-bounce),
                   (29, 8-bounce), (33, 14-bounce), (33, 22-bounce),
                   (29, 19-bounce), (28, 14-bounce), (20, 14-bounce),
                   (19, 21-bounce)], fill=cloth)
        d.line([(17, 14-bounce), (22, 10-bounce), (29, 11-bounce)], fill=light)
        d.rectangle((20, 20-bounce, 29, 23-bounce), fill=outline)
        d.point((22, 18-bounce), fill=accent)
        d.point((27, 18-bounce), fill=accent)
        # Small pixel crossbow distinguishes the ranged enemy.
        d.rectangle((25, 32, 40, 34), fill="#75523a")
        d.line([(34, 27), (40, 31), (40, 35), (34, 39)], fill=accent, width=2)
        d.line([(37, 28), (37, 38)], fill="#d4d0aa")
    return im


def sheet(kind, frames):
    result = Image.new("RGBA", (48 * frames, 63))
    for i in range(frames):
        result.paste(fighter(kind, i), (48 * i, 0))
    return result


sheet("warrior", 9).save(MAPS / "Warrior.png")
sheet("raider", 4).save(TEXTURES / "raider_pixel.png")
sheet("scout", 4).save(TEXTURES / "scout_pixel.png")

# Shoulder pivot is (1, 6); the gloved hand and grip meet at x=17.
arm = Image.new("RGBA", (22, 12))
d = ImageDraw.Draw(arm)
d.polygon([(0, 3), (7, 1), (15, 3), (18, 5), (17, 9), (7, 11), (0, 9)], fill="#19202a")
d.polygon([(1, 4), (7, 2), (15, 4), (15, 8), (7, 10), (1, 8)], fill="#607183")
d.line([(2, 4), (7, 3), (13, 4)], fill="#a8b8c2", width=2)
d.rectangle((15, 4, 20, 8), fill="#394556")
d.rectangle((18, 5, 21, 8), fill="#d1a376")
d.line([(16, 9), (20, 9)], fill="#19202a")
arm.save(TEXTURES / "warrior_arm_pixel.png")

# Sword is 48x16, designed to point right from a pixel-art hand.
sword = Image.new("RGBA", (48, 16))
d = ImageDraw.Draw(sword)
d.rectangle((2, 6, 14, 9), fill="#54392c")
d.rectangle((3, 7, 12, 7), fill="#c5995a")
d.rectangle((13, 2, 16, 13), fill="#a67a48")
d.rectangle((16, 5, 38, 10), fill="#667b88")
d.polygon([(17, 5), (39, 5), (47, 8), (39, 10), (17, 10)], fill="#b0bfca")
d.line([(18, 6), (39, 6)], fill="#e0e3d3")
sword.save(TEXTURES / "sword_pixel.png")

bow = Image.new("RGBA", (30, 46))
d = ImageDraw.Draw(bow)
d.line([(13, 3), (19, 6), (24, 14), (25, 23), (24, 31),
        (19, 39), (13, 43)], fill="#503a2d", width=4)
d.line([(13, 3), (19, 6), (23, 14), (24, 23), (23, 31),
        (19, 39), (13, 43)], fill="#aa7048", width=2)
d.line([(13, 3), (9, 23), (13, 43)], fill="#e8d7a2")
d.rectangle((8, 22, 29, 24), fill="#9d7950")
d.polygon([(29, 21), (29, 25), (30, 23)], fill="#d8dddb")
bow.save(TEXTURES / "bow_pixel.png")

print("Generated original pixel characters and weapons")
