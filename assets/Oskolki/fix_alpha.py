from PIL import Image
import numpy as np

base = r"C:\My Game\OskolkiBarera\assets\Oskolki\MainMenu"

# 1. Рамка: убираем впечённую шахматку
im = Image.open(base + r"\Buttons\button_frame.png").convert("RGBA")
a = np.array(im).astype(np.int16)
r, g, b = a[..., 0], a[..., 1], a[..., 2]
mx = np.maximum(np.maximum(r, g), b)
mn = np.minimum(np.minimum(r, g), b)
is_gray  = (mx - mn) < 12
is_light = mn > 150
checker  = is_gray & is_light
edge     = is_gray & ~checker & (mn > 110)
a[..., 3] = np.where(checker, 0, a[..., 3])
a[..., 3] = np.where(edge, (a[..., 3] * 0.4).astype(np.int16), a[..., 3])
Image.fromarray(a.astype(np.uint8)).save(base + r"\Buttons\button_frame_clean.png")
print("button_frame_clean.png готов")

# 2. Лого: чёрный фон -> прозрачный
im = Image.open(base + r"\logo.png").convert("RGBA")
a = np.array(im).astype(np.float32)
lum = a[..., :3].max(axis=2)
a[..., 3] = np.clip(lum * 2.0 - 20, 0, 255)
Image.fromarray(a.astype(np.uint8)).save(base + r"\logo_clean.png")
print("logo_clean.png готов")
