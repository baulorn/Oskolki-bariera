
from pathlib import Path

ROOT = Path(r"C:\My Game\OskolkiBarera")
OUTPUT = ROOT / "tools" / "interface_mockup.html"

OUTPUT.parent.mkdir(parents=True, exist_ok=True)

html = r"""<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>Осколки барьера — интерфейс</title>

<style>
* {
    box-sizing: border-box;
}

body {
    margin: 0;
    background: #080b10;
    color: #dce8f4;
    font-family: Georgia, serif;
}

/* ПЕРЕКЛЮЧАТЕЛИ */

.toolbar {
    display: flex;
    justify-content: center;
    gap: 8px;
    padding: 12px;
}

.toolbar button {
    background: #172433;
    color: #c9d9e8;
    border: 1px solid #52677e;
    padding: 10px 20px;
    cursor: pointer;
    font-family: inherit;
}

.toolbar button.active,
.toolbar button:hover {
    background: #29445c;
    border-color: #9ac9ed;
    color: white;
}

/* ИГРОВОЕ ПОЛЕ */

.stage {
    position: relative;
    width: min(100vw, 177.7778vh);
    aspect-ratio: 16 / 9;
    margin: 0 auto 20px;
    overflow: hidden;

    background:
        radial-gradient(
            ellipse at 50% 35%,
            #263746,
            #111c28 45%,
            #080b10 85%
        );

    border: 1px solid #28394a;
}

.atmosphere {
    position: absolute;
    inset: 0;

    background:
        linear-gradient(
            180deg,
            #05080b22,
            transparent 45%,
            #030609dd
        ),
        radial-gradient(
            ellipse at center,
            transparent 10%,
            #02050988
        );
}

/* ВЕРХНЯЯ ПАНЕЛЬ */

.top-left {
    position: absolute;
    top: 4%;
    left: 3%;
    display: flex;
    align-items: center;
    gap: 16px;
}

.emblem {
    width: 75px;
    height: 75px;
    object-fit: contain;
}

.chapter {
    color: #a9c5dc;
    font-size: clamp(12px, 1.1vw, 22px);
    letter-spacing: 3px;
    text-transform: uppercase;
    text-shadow: 0 0 12px #80bce9;
}

.top-right {
    position: absolute;
    top: 4%;
    right: 3%;
    display: flex;
    gap: 20px;
}

.top-right img {
    width: 48px;
    height: 48px;
    object-fit: contain;
    filter: drop-shadow(0 0 8px #5799d0);
}

/* ДИАЛОГОВОЕ ОКНО */

.dialogue {
    position: absolute;
    width: 76%;
    left: 12%;
    bottom: 3%;
}

.dialogue-frame {
    display: block;
    width: 100%;
    height: auto;
    filter: drop-shadow(0 8px 18px #000);
}

/* ИМЯ ПЕРСОНАЖА */

.speaker-name {
    position: absolute;

    /*
       Имя опущено внутрь верхней декоративной
       плашки рамки.
    */

    top: 20%;
    left: 50%;
    transform: translateX(-50%);

    width: 25%;
    height: 6%;

    display: flex;
    justify-content: center;
    align-items: center;

    /*
       Отдельный тёмный фон под именем.
       Он не заменяет и не закрывает всю рамку.
    */

    background: rgba(5, 12, 20, 0.92);

    border: 1px solid rgba(112, 169, 207, 0.4);
    border-radius: 3px;

    color: #a8d7f4;
    font-family: Georgia, serif;
    font-size: clamp(16px, 1.4vw, 27px);
    font-weight: normal;
    letter-spacing: 2px;

    text-align: center;

    text-shadow:
        0 0 5px #4c9bd5,
        0 0 10px #4c9bd5,
        0 0 16px #286da5;

    z-index: 3;
    pointer-events: none;
}

/* ТЕКСТ ДИАЛОГА */

.dialogue-content {
    position: absolute;
    top: 27%;
    left: 13%;
    width: 74%;
    height: 52%;

    display: flex;
    flex-direction: column;
    justify-content: center;
    text-align: center;
}

.dialogue-text {
    color: #d9e1e9;
    font-size: clamp(13px, 1.15vw, 22px);
    line-height: 1.55;
    text-shadow: 0 2px 4px #000;
}

/* ВАРИАНТЫ ВЫБОРА */

.choices {
    position: absolute;
    width: 48%;
    left: 26%;
    bottom: 9%;

    display: flex;
    flex-direction: column;
    gap: 9px;
}

.choice {
    position: relative;
    width: 100%;
    border: 0;
    padding: 0;
    background: transparent;
    cursor: pointer;

    color: #dceafa;
    font-family: Georgia, serif;
    font-size: clamp(12px, 1vw, 20px);
    text-shadow: 0 2px 5px #000;
}

.choice img {
    display: block;
    width: 100%;
    height: auto;
    filter: drop-shadow(0 3px 7px #000);
    transition: 0.2s;
}

.choice span {
    position: absolute;
    inset: 0;
    display: flex;
    justify-content: center;
    align-items: center;
    padding: 0 12%;
}

.choice:hover img {
    filter:
        drop-shadow(0 0 12px #69baff)
        brightness(1.25);
}

/* КАРТОЧКА ПЕРСОНАЖА */

.character-card {
    position: absolute;
    height: 84%;
    width: auto;
    max-width: 42%;
    left: 50%;
    top: 9%;
    transform: translateX(-50%);
    object-fit: contain;
    filter: drop-shadow(0 10px 25px #000);
}

.character-note {
    position: absolute;
    left: 8%;
    bottom: 10%;
    width: 25%;
    color: #c2d4e5;
    line-height: 1.6;
    font-size: clamp(12px, 1vw, 19px);
    text-shadow: 0 2px 5px black;
}

.shard {
    position: absolute;
    height: 35%;
    width: auto;
    right: 8%;
    top: 28%;
    object-fit: contain;
    filter: drop-shadow(0 0 18px #438bc5);
}

.hidden {
    display: none !important;
}

.footer {
    text-align: center;
    color: #62778c;
    font: 12px Arial, sans-serif;
    padding: 0 0 16px;
}

@media (max-width: 700px) {
    .toolbar {
        gap: 3px;
    }

    .toolbar button {
        padding: 7px 9px;
        font-size: 11px;
    }
}
</style>
</head>

<body>

<div class="toolbar">

    <button class="active"
        onclick="showMode('dialogue', this)">
        Диалог
    </button>

    <button
        onclick="showMode('choices', this)">
        Выбор
    </button>

    <button
        onclick="showMode('character', this)">
        Персонаж
    </button>

</div>

<main class="stage">

    <div class="atmosphere"></div>

    <!-- ЭМБЛЕМА И НАЗВАНИЕ -->

    <div class="top-left">

        <img
            class="emblem"
            src="../assets/Oskolki/GameUI/Gemini_Generated_Image_46281cf09a3b19cc (3).png"
            alt="Эмблема Ордена">

        <div class="chapter">
            Осколки барьера
        </div>

    </div>

    <!-- ВЕРХНИЕ ЭЛЕМЕНТЫ -->

    <div class="top-right">

        <img
            src="../assets/Oskolki/GameUI/Gemini_Generated_Image_46281cf09a3b19cc (2).png"
            alt="Символ барьера">

        <img
            src="../assets/Oskolki/GameUI/Gemini_Generated_Image_46281cf09a3b19cc (1).png"
            alt="Кристалл">

    </div>

    <!-- ДИАЛОГ -->

    <section id="dialogue" class="dialogue">

        <img
            class="dialogue-frame"
            src="../assets/Oskolki/GameUI/Диалог.png"
            alt="Окно диалога">

        <!-- Имя поверх существующей рамки -->

        <div class="speaker-name">
            ИЛАРА
        </div>

        <!-- Реплика -->

        <div class="dialogue-content">

            <div class="dialogue-text">
                Барьер слабеет с каждым днём.<br>
                Ещё недавно его свет простирался до самых гор.<br>
                Теперь же тьма подбирается всё ближе.
            </div>

        </div>

    </section>

    <!-- ВЫБОР -->

    <section id="choices" class="choices hidden">

        <button class="choice">

            <img
                src="../assets/Oskolki/GameUI/кнопка выбора.png"
                alt="Вариант выбора">

            <span>
                Спросить о природе Барьера
            </span>

        </button>

        <button class="choice">

            <img
                src="../assets/Oskolki/GameUI/кнопка выбора.png"
                alt="Вариант выбора">

            <span>
                Промолчать и осмотреться
            </span>

        </button>

        <button class="choice">

            <img
                src="../assets/Oskolki/GameUI/кнопка выбора.png"
                alt="Вариант выбора">

            <span>
                Потребовать объяснений
            </span>

        </button>

    </section>

    <!-- ПЕРСОНАЖ -->

    <section id="character" class="hidden">

        <img
            class="character-card"
            src="../assets/Oskolki/GameUI/Перс.png"
            alt="Карточка персонажа">

        <div class="character-note">

            <h2>ИЛАРА</h2>

            Хранительница Барьера.<br>
            Член Ордена Стражей.<br><br>

            <span style="color:#91c9ef">
                Карточка персонажа
            </span>

        </div>

        <img
            class="shard"
            src="../assets/Oskolki/GameUI/Gemini_Generated_Image_46281cf09a3b19cc.png"
            alt="Осколок кристалла">

    </section>

</main>

<div class="footer">
    Концептуальный макет интерфейса · Осколки барьера · 16:9
</div>

<script>
function showMode(mode, button) {

    const modes = [
        'dialogue',
        'choices',
        'character'
    ];

    for (const id of modes) {

        document
            .getElementById(id)
            .classList
            .toggle('hidden', id !== mode);

    }

    document
        .querySelectorAll('.toolbar button')
        .forEach(b => b.classList.remove('active'));

    button.classList.add('active');
}
</script>

</body>
</html>
"""

OUTPUT.write_text(html, encoding="utf-8")

print()
print("============================================")
print(" МАКЕТ ИНТЕРФЕЙСА СОЗДАН")
print("============================================")
print(f"Файл: {OUTPUT}")
print()
"""

OUTPUT.write_text(html, encoding="utf-8")

print("Макет создан:", OUTPUT)
