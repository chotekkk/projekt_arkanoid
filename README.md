# Arkanoid

Klasyczna gra zręcznościowa **Arkanoid** napisana obiektowo w języku **C++** z wykorzystaniem biblioteki graficznej **SFML 3**. Projekt został zaprojektowany zgodnie z zasadą jednej odpowiedzialności, silną hermetyzacją, polimorficznym systemem bonusów oraz zestawem automatycznych testów jednostkowych w frameworku **Catch2 v3**.

## Funkcjonalności

- **Menu główne i maszyna stanów (`AppState`):** płynne przełączanie między ekranami *Nowa gra*, *Wczytaj gre*, *Ostatnie wyniki (TOP 10)* oraz *Wyjscie*.
- **Plansza i fizyka gry:** siatka 42 klocków (`6 × 7`) z trzema poziomami wytrzymałości (1–3 HP) oznaczonymi kolorami (czerwony, żółty, magenta), odbicia piłki od ścian, górnej krawędzi paletki oraz klocków, a także blokada paletki na granicach okna.
- **Punktacja i HUD:** `+10 pkt` za trafienie klocka, `+20 pkt` premii za jego całkowite rozbicie, bieżący licznik punktów i pozostałych klocków na górnym pasku oraz ekran podsumowania po wygranej lub przegranej.
- **Polimorficzny system bonusów:** 35% szans na wypadnięcie kapsuły po rozbiciu klocka (`WidePaddleBonus` poszerza paletkę ze `100 px` do `150 px` na `8 s`, z odliczaniem niezależnym od liczby klatek na sekundę).
- **Zapis i odczyt stanu gry (`zapis.txt`):** zapis pozycji paletki, położenia i wektora prędkości piłki, wszystkich żywych klocków z ich HP oraz punktacji pod klawiszem `F5`, z walidacją etykiet przy wczytywaniu.
- **Trwały ranking TOP 10 (`wyniki.txt`):** automatyczne dopisywanie wyniku po zakończeniu rundy, stabilne sortowanie malejące oraz rozróżnienie statusu kolorem (`WYGRANA` na zielono, `PRZEGRANA` na czerwono).
- **Testy jednostkowe (Catch2 v3):** 10 izolowanych przypadków testowych (`TEST_CASE` / `SECTION`) kompilowanych do osobnego pliku wykonywalnego `tests.exe` i uruchamianych w konsoli bez otwierania okna gry oraz bez zależności od pliku czcionki.

## Architektura i diagram klas

Punkt wejścia (`main.cpp`) tworzy wyłącznie instancję klasy `Application`, która odpowiada za okno SFML, maszynę stanów i główną pętlę gry (`processEvents` → `update` → `render`). Logika rozgrywki w `Game` jest oddzielona od serializacji (`GameState`), rankingu (`ScoreManager`), fizycznej klawiatury (`InputState`) oraz kodu testów jednostkowych (`Tests.cpp`).

```mermaid
classDiagram
    class Application {
        -RenderWindow m_window
        -AppState m_currentState
        +run() void
        -processEvents() void
        -update(Time dt) void
        -render() void
    }

    class Menu {
        -int selectedItem
        +przesunG() void
        +przesunD() void
        +getSelectedItem() int
        +draw(RenderWindow) void
    }

    class ScoreManager {
        -vector~ScoreEntry~ m_scores
        +addScore(int, bool) void
        +draw(RenderTarget) void
    }

    class Game {
        -Paletka m_paletka
        -Pilka m_pilka
        -vector~Stone~ m_bloki
        -vector~unique_ptr~Bonus~~ m_bonuses
        +update(Time, InputState) void
        +render(RenderTarget) void
        +applyState(GameState) void
        +activateWidePaddle(float, float) void
    }

    class InputState {
        +bool moveLeft
        +bool moveRight
    }

    class GameState {
        -vector~BlockData~ blocks
        -int score
        +capture(...) void
        +saveToFile(string) bool
        +loadFromFile(string) bool
        +apply(...) void
    }

    class Paletka {
        +moveLeft() void
        +moveRight() void
        +setSzerokosc(float) void
        +clampToBounds(float) void
    }

    class Pilka {
        +move() void
        +collideWalls(float) void
        +collidePaddle(Paletka) bool
        +reset(Vector2f, Vector2f) void
    }

    class Stone {
        -RectangleShape m_shape
        -int m_punktyZycia
        +trafienie() void
        +isDestroyed() bool
    }

    class Bonus {
        <<abstract>>
        #RectangleShape m_shape
        #bool m_active
        +update() void
        +apply(Game)* void
    }

    class WidePaddleBonus {
        +apply(Game) void
    }

    Application *-- Menu
    Application *-- ScoreManager
    Application *-- Game
    Application ..> GameState : zapis / odczyt
    Game *-- Paletka
    Game *-- Pilka
    Game *-- Stone : 0..42
    Game *-- Bonus : unique_ptr
    Game ..> InputState : sterowanie
    Game ..> GameState : applyState
    Bonus <|-- WidePaddleBonus
```

## Struktura projektu

| Plik | Odpowiedzialność |
| :--- | :--- |
| `main.cpp` | Cienki punkt wejścia — tworzy obiekt `Application` i uruchamia `Application::run()`. |
| `App.h` / `App.cpp` | Klasa `Application`: okno `800 × 600` (60 FPS), maszyna stanów `AppState` oraz pętla gry (`processEvents`, `update`, `render`). |
| `Menu.h` / `Menu.cpp` | Wyświetlanie 4 pozycji menu głównego i obsługa podświetlenia z zawijaniem na końcach listy. |
| `Game.h` / `Game.cpp` | Silnik rozgrywki, struktura `InputState`, generowanie planszy, kolizje, punktacja, system bonusów, HUD i ekran końcowy. |
| `Paletka.h` / `Paletka.cpp` | Ruch paletki, blokada na krawędziach planszy i symetryczna zmiana szerokości. |
| `Pilka.h` / `Pilka.cpp` | Fizyka piłki, odbicia od ścian oraz górnej krawędzi paletki, reset pozycji i prędkości. |
| `Stone.h` / `Stone.cpp` | Pojedynczy klocek (kompozycja z prywatnym `sf::RectangleShape`), punkty życia i statyczna tabela kolorów `m_colorLUT`. |
| `Bonus.h` / `Bonus.cpp` | Abstrakcyjna klasa bazowa `Bonus` (`apply = 0`, wirtualny destruktor) oraz konkretny bonus `WidePaddleBonus`. |
| `GameState.h` / `GameState.cpp` | Wzorzec *Memento / Snapshot* — przechwytywanie, zapis i wczytywanie stanu gry (`zapis.txt`). |
| `ScoreManager.h` / `ScoreManager.cpp` | Trwały ranking TOP 10 (`wyniki.txt`), sortowanie malejące i renderowanie tabeli wyników. |
| `Tests.cpp` | Zestaw 10 testów jednostkowych w **Catch2 v3** (`TEST_CASE`, `SECTION`, `Catch::Approx`) ze strażnikiem RAII `TempFileGuard` sprzątającym pliki tymczasowe. |
| `arial.ttf` | Plik czcionki wykorzystywany przez menu, HUD, ekran końcowy i tabelę wyników. |

## Zastosowane mechanizmy C++ i SFML 3

- **Hermetyzacja i kompozycja:** obiekty graficzne SFML są prywatnymi polami klas (np. `m_shape` w `Stone`), dzięki czemu kod zewnętrzny nie może zmienić wyglądu klocka z pominięciem logiki HP; `Game` udostępnia swoje obiekty wyłącznie przez stałe referencje `const&`.
- **Polimorfizm i zarządzanie pamięcią (RAII):** spadające bonusy są przechowywane w `std::vector<std::unique_ptr<Bonus>>` z wirtualnym destruktorem (`virtual ~Bonus() = default`). Pamięć jest zwalniana automatycznie bez ręcznych wywołań `new` / `delete`, a w testach sprzątaniem plików tymczasowych zarządza strażnik RAII `TempFileGuard`.
- **Bezpieczne usuwanie z wektorów:** zniszczone klocki i nieaktywne bonusy są usuwane poza pętlą kolizji za pomocą idiomu `erase` + `std::remove_if` z wyrażeniami lambda (brak problemu unieważniania iteratorów).
- **Testowalność przez wstrzykiwanie zależności:** wejście gracza przekazywane jest strukturą `InputState`, a konstruktory `Game` i `ScoreManager` przyjmują parametr `bool loadAssets = true`, umożliwiając testy bez zasobów graficznych i bez okna SFML.
- **Nowoczesny C++17 i API SFML 3:** `std::optional` w `pollEvent()`, `findIntersection()`, `std::stable_sort`, `std::mt19937`, `std::filesystem`, `static constexpr` oraz `enum class`.

## Wymagania, kompilacja i uruchomienie

### Wymagania
- Kompilator wspierający standard **C++17** (np. `g++` w środowisku MSYS2 UCRT64)
- Biblioteka **SFML 3** (`sfml-graphics`, `sfml-window`, `sfml-system`)
- Framework **Catch2 v3** (`Catch2`, `Catch2Main`) — wymagany wyłącznie do kompilacji testów jednostkowych (instalacja w MSYS2 UCRT64: `pacman -S mingw-w64-ucrt-x86_64-catch`)

### Kompilacja i uruchomienie gry (`g++` / MSYS2)

```bash
g++ -std=c++17 main.cpp App.cpp Bonus.cpp Game.cpp GameState.cpp Menu.cpp Paletka.cpp Pilka.cpp ScoreManager.cpp Stone.cpp -o arkanoid.exe -lsfml-graphics -lsfml-window -lsfml-system
./arkanoid.exe
```

### Kompilacja i uruchomienie testów jednostkowych (Catch2 v3)

Testy są kompilowane jako osobny plik wykonywalny (bez `main.cpp` — funkcję `main()` dostarcza biblioteka `Catch2Main`):

```bash
g++ -std=c++17 Tests.cpp Bonus.cpp Game.cpp GameState.cpp Paletka.cpp Pilka.cpp ScoreManager.cpp Stone.cpp -o tests.exe -lCatch2Main -lCatch2 -lsfml-graphics -lsfml-window -lsfml-system
./tests.exe
```

Przydatne flagi Catch2:
- `./tests.exe -s` — wyświetla wszystkie asercje (również zaliczone),
- `./tests.exe "[game]"` — uruchamia wyłącznie testy z wybranym tagiem,
- `./tests.exe --list-tests` — wypisuje listę dostępnych przypadków testowych.

### Uwagi uruchomieniowe
- Plik czcionki **`arial.ttf`** musi znajdować się w katalogu roboczym obok `arkanoid.exe`.
- W systemie Windows przy uruchamianiu pliku `.exe` poza środowiskiem z ustawioną zmienną `PATH` wymagane biblioteki dynamiczne SFML (`.dll`) muszą znajdować się w tym samym katalogu co plik wykonywalny.
- Pliki `zapis.txt` oraz `wyniki.txt` tworzą się automatycznie podczas działania programu (odpowiednio po zapisie klawiszem `F5` i po zakończeniu pierwszej rozgrywki).

## Sterowanie

| Ekran | Klawisz | Działanie |
| :--- | :--- | :--- |
| **Menu główne** | `W` / `S` lub `↑` / `↓` | Wybór pozycji w menu |
| **Menu główne** | `Enter` | Zatwierdzenie wybranej opcji |
| **Rozgrywka** | `A` / `D` lub `←` / `→` | Ruch paletką w lewo / w prawo |
| **Rozgrywka** | `F5` | Zapisanie bieżącego stanu gry do `zapis.txt` |
| **Rozgrywka** | `Esc` | Powrót do menu głównego |
| **Ekran końcowy** | `Enter` / `Esc` | Nowa rozgrywka / powrót do menu |
| **Tabela wyników** | `Esc` | Powrót do menu głównego |

## Format plików danych

### Zapis stanu gry (`zapis.txt`)
Plik tekstowy z jawnymi etykietami kontrolnymi weryfikowanymi w `GameState::loadFromFile()` (z zachowaniem kompatybilności wstecznej w przypadku braku końcowej linii `SCORE`):

```text
PADDLE 400 540
BALL 412.5 298.0 4 -4
BLOCKS_COUNT 3
0 50 3
133.667 50 2
267.333 77 1
SCORE 170
```

*(W wierszach klocków zapisywane są kolejno współrzędne `x`, `y` oraz aktualna wytrzymałość `hp`.)*

### Ranking wyników (`wyniki.txt`)
Każdy wiersz zawiera parę `<punkty> <status>`, posortowaną malejąco i ograniczoną do 10 najlepszych wpisów:

```text
1260 WYGRANA
640 PRZEGRANA
310 PRZEGRANA
```

## Testy jednostkowe (Catch2 v3)

Plik `Tests.cpp` weryfikuje wszystkie główne moduły projektu za pomocą makr `TEST_CASE`, `SECTION`, `REQUIRE`, `CHECK` oraz porównań zmiennoprzecinkowych `Catch::Approx`, a struktura `TempFileGuard` automatycznie usuwa pliki tymczasowe (`test_state.tmp`, `test_scores.tmp`):

| Tag | Zakres przypadku testowego |
| :--- | :--- |
| `[paletka]` | Ruch paletki w lewo oraz blokada `clampToBounds` przy lewej i prawej krawędzi |
| `[pilka]` | Odbicie piłki od ściany lewej i górnej |
| `[pilka]` | Odbicie od paletki oraz brak fałszywej kolizji poza jej zasięgiem |
| `[stone]` | Utrata HP po trafieniu i oznaczenie zniszczenia przy `0 HP` |
| `[bonus][game]` | Spadanie bonusu, poszerzenie paletki (`100 px` → `150 px`) i wygaśnięcie po `8 s` |
| `[gamestate]` | Pełny cykl `capture` → `saveToFile` → `loadFromFile` → `apply` |
| `[scores]` | Sortowanie malejące wyników i trwały zapis/odczyt w `ScoreManager` |
| `[game]` | Inicjalizacja 42 klocków na starcie i sterowanie przez wstrzyknięty `InputState` |
| `[game]` | Zbicie ostatniego klocka, naliczenie `+30 pkt` i wykrycie wygranej |
| `[game]` | Wykrycie przegranej oraz pełny reset gry |

---

**Autor:** Bartosz Chodkowski  
**Uczelnia:** Politechnika Gdańska, Wydział Elektrotechniki i Automatyki (Automatyka, Robotyka i Systemy Sterowania)  
**Rok akademicki:** 2026/2027
