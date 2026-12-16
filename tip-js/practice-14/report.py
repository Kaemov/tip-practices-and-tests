from pathlib import Path
from docx import Document
from docx.shared import Cm, Pt
from docx.enum.text import WD_ALIGN_PARAGRAPH as Align
import sys

base = Path(__file__).resolve().parent
def read(name):
    return (base / name).read_text(encoding="utf-8").strip()

doc = Document()
s = doc.sections[0]
s.page_width, s.page_height = Cm(21), Cm(29.7)
s.left_margin, s.right_margin = Cm(2.5), Cm(1.7)
s.top_margin, s.bottom_margin = Cm(1.9), Cm(1.8)
normal = doc.styles['Normal']
normal.font.name = 'Times New Roman'
normal.font.size = Pt(13)
normal.paragraph_format.line_spacing = 1.1
normal.paragraph_format.space_after = Pt(7)
doc.core_properties.author = 'Каемов Егор Владиславович'
doc.core_properties.title = 'Контрольная работа № 5. Технологии индустриального программирования'
s.header.paragraphs[0].add_run('Технологии индустриального программирования                                      КР № 5').font.size = Pt(10)
tests = read('../practice-13/tests/postgres.test.js')
sections = [
('Откат транзакции', 'Задача и запись в журнале сохраняются вместе. В тесте передаю действие bad. Таблица events разрешает только created и updated. После ошибки 23514 проверяю, что в tasks не осталось задачи с этим названием.',
read('../practice-13/store.js').split('export async function createTask')[1],
'Проверка отката и количества записей в tasks'),
('Проверка API и базы данных', 'Отправляю POST с уникальным названием. По полученному id ищу задачу и событие в базе. Затем проверяю, что GET возвращает эту же задачу.',
tests[tests.index("test('POST"):tests.index("test('Пустое")].strip(),
'Тесты отката, создания задачи и проверки пустого названия'),
('Запуск в Docker', 'Из папки practice-14 запускаю docker compose up --build. Сервис db хранит данные PostgreSQL в томе data. Сервис app запускает Node.js на порту 5505 после проверки готовности базы.',
read('Dockerfile')+'\n\n'+read('compose.yaml'),
'Список контейнеров приложения и базы данных'),
('Проверка состояния сервера', 'Запрос GET /api/health проверяет связь с базой. При успехе сервер возвращает время работы и расход памяти. Если база недоступна, ответ 503 позволяет Docker отметить контейнер как неисправный. В журнале сохраняются время, метод, адрес и код ответа.',
read('health.js')+'\n\n'+read('logger.js'),
'Ответ сервера и запись о запросе в журнале')]
for i,(title,body,code,caption) in enumerate(sections,1):
    if i == 1:
        p = doc.add_paragraph()
        p.alignment = Align.CENTER
        r = p.add_run('Контрольная работа № 5')
        r.bold = True
        r.font.size = Pt(17)
        doc.add_paragraph('Каемов Егор Владиславович, группа ЭФБО-16-25\n16 декабря 2026 г.').alignment = Align.CENTER
        code = 'export async function createTask'+code
    p = doc.add_paragraph()
    p.paragraph_format.page_break_before = i > 1
    r = p.add_run(f'{i}. {title}')
    r.font.size, r.bold = Pt(15), True
    doc.add_paragraph(body)
    p = doc.add_paragraph()
    p.paragraph_format.line_spacing = Pt(10 if i==3 else 12)
    r = p.add_run(code)
    r.font.name, r.font.size = 'Courier New', Pt(8.5 if i==3 else 9.5)
    if '--draft' not in sys.argv:
        doc.add_picture(str(base / f'screens/{i}.png'), width=Cm(16.6))
    else:
        caption = 'Требуется снимок запуска. ' + caption
    p = doc.add_paragraph()
    p.alignment = Align.CENTER
    r = p.add_run(caption)
    r.italic, r.font.size = True, Pt(11)
doc.save(base.parent / 'reports' / 'КР5_ЭФБО-16-25_КаемовЕВ.docx')
