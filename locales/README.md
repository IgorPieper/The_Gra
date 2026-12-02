# Lokalizacja PL / EN

Polska fabuła pozostaje tekstem źródłowym. Angielski słownik jest w `en.json`,
a `en.generated.h` zawiera jego wersję dołączaną do samodzielnego EXE.
Po edycji JSON uruchom `python tools/generate-locales.py`, a następnie
standardowy skrypt kompilacji. Gracz nie potrzebuje Pythona ani słownika.

Tłumaczenie zachowuje klawisze wyborów i rozwiązania zagadek. Łacińskie
hasło kultystów, oznaczenie mapy M i celowo uszkodzony tekst wirusa
pozostają elementami świata gry.

Przykłady adaptacji:

- LEGO-las / „the brick-wood elf”: Legolas i las z klocków LEGO.
- „Your horse in shining knight”: odwrócony koń na białym rycerzu.
- Pirate Bay, pobieranie, Tor i Enty: zachowane aluzje do piractwa i torrentów.
- „XP-erienced Meadow”, pagórki i czterokolorowa flaga: pulpit Windows XP.
- Mount Sus-picion: Among Us, kolory postaci, impostor i sus.
- Green Minus: parodia organizacji pomocowych i czerwonego krzyża.
- Pacanów: zachowana nazwa i koza, ze wzmianką o podkuwaniu kopyt,
  by angielski czytelnik otrzymał wskazówkę do Koziołka Matołka.
- Hen-terelles i Thief-fles: angielskie gry słowne na grzybach/kurach
  oraz czekoladkach/złodziejach zamiast niezrozumiałych dosłowności.

Test `windows/menu-smoke.cpp` sprawdza słownik, wybór języka, zapis odkryć
i rzeczywisty przebieg gry od startu przez laboratorium do finału oraz
powrotu do menu w obu językach. `windows/port-smoke.cpp` pilnuje geometrii
mapy, znacznika bohatera, polskich znaków i kwadratowych paneli.
`windows/progress-smoke.cpp` sprawdza reset, nawigację, prywatny profil,
pomijanie ze skutkami zdarzeń i zatrzymanie przy nowych tekstach oraz
wymianie przedmiotów. `windows/window-smoke.cpp` sprawdza renderowane
kolory i ramkę przycisku oraz niezmienny rozmiar okna i czcionki.
