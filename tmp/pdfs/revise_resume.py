from pathlib import Path
from io import BytesIO
import pdfplumber
from pypdf import PdfReader, PdfWriter
from reportlab.pdfgen import canvas
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont

ROOT = Path(__file__).resolve().parents[2]
SOURCE = Path(r'C:\Users\TR\Desktop\CarGame\RoadWeaponGame\output\pdf\RESUME_CBK_Updated.pdf')
OUTPUT = ROOT / 'output/pdf/RESUME_CBK_Reviewed.pdf'
for name, file in [('Calibri', 'calibri.ttf'), ('Calibri-Bold', 'calibrib.ttf'), ('Calibri-Italic', 'calibrii.ttf')]:
    pdfmetrics.registerFont(TTFont(name, str(Path('C:/Windows/Fonts') / file)))

# User-requested review draft: describe the envisioned completed project.
bullets = [
    'Developed a first-person escape-room game using Unreal Engine, C++, and Blueprints.',
    'Designed exploration-based gameplay where players discover clues and solve puzzles to escape.',
    'Implemented object interaction, item collection, and locked-door mechanics linked to puzzle progression.',
    'Created an atmospheric 3D environment with lighting, sound cues, and animated interactive objects.',
]
overlay = BytesIO()
c = canvas.Canvas(overlay, pagesize=(612, 792))
c.setFont('Calibri', 10)
c.drawString(54.025, 106, 'EscapeRoom - First-Person Puzzle Adventure Game')
for i, line in enumerate(bullets):
    assert pdfmetrics.stringWidth(line, 'Calibri', 10) < 487
    y = 92.75 - i * 13.25
    c.drawString(63.025, y, '\u25aa')
    c.drawString(72.025, y, line)
c.save()
overlay.seek(0)

# Preserve all page-two character positions and rules, closing the removed line's gap.
second = BytesIO()
c = canvas.Canvas(second, pagesize=(612, 792))
with pdfplumber.open(SOURCE) as pdf:
    page = pdf.pages[1]
    for char in page.chars:
        if 113 < char['top'] < 126:
            continue
        shift = 13.25 if char['top'] >= 126 else 0
        font = 'Calibri-Bold' if 'Bold' in char['fontname'] else 'Calibri'
        c.setFont(font, char['size'])
        c.drawString(char['x0'], char['matrix'][5] + shift, char['text'])
    for rect in page.rects:
        shift = 13.25 if rect['top'] >= 126 else 0
        c.rect(rect['x0'], rect['y0'] + shift, rect['width'], rect['height'], stroke=0, fill=1)
c.save()
second.seek(0)
original = PdfReader(SOURCE)
original.pages[0].merge_page(PdfReader(overlay).pages[0])
writer = PdfWriter()
writer.add_page(original.pages[0])
writer.add_page(PdfReader(second).pages[0])
writer.add_metadata({'/Title': 'Celil Baturalp Kapan - Resume', '/Author': 'Celil Baturalp Kapan', '/Subject': 'Review draft with envisioned completed EscapeRoom project'})
OUTPUT.parent.mkdir(parents=True, exist_ok=True)
with OUTPUT.open('wb') as f:
    writer.write(f)
with pdfplumber.open(OUTPUT) as pdf:
    assert len(pdf.pages) == 2
    assert 'Currently under development' not in pdf.pages[1].extract_text()
    assert 'EscapeRoom - First-Person Puzzle Adventure Game' in pdf.pages[0].extract_text()
print(OUTPUT)
