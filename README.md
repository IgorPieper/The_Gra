# The_Gra 2.0

## Download and play —> Windows

Download **[The_Gra_2.0_Windows.zip](https://github.com/IgorPieper/The_Gra/releases/download/v2.0/The_Gra_2.0_Windows.zip)**,
extract it and double-click **gra.exe**. No installation, compiler, extra
libraries or internet connection is needed to play. Windows 10/11 x64.

You can also use GitHub's **Code → Download ZIP**: the ready-to-play
`gra.exe` is included in the repository's main folder.

A text-style adventure with nine endings, mouse and keyboard controls,
English and Polish. English is the default language. Endings and reading
history are stored locally; every playthrough starts fresh. Player progress
is never bundled with the game or repository.

## Pobierz i zagraj —> Windows

Pobierz paczkę z **[wydania 2.0](https://github.com/IgorPieper/The_Gra/releases/tag/v2.0)**,
rozpakuj i uruchom `gra.exe`. Gotowy EXE znajduje się też w głównym folderze
repozytorium — wystarczy pobrać projekt przez **Code → Download ZIP**.

Tekstowa gra przygodowa w C++. Oryginalna fabuła i mechanika zostały zachowane.

## Uruchamianie w Windows

Kliknij dwukrotnie `gra.exe`. Plik jest samodzielny: nie wymaga ncurses,
WSL, konsoli, połączenia z internetem ani instalacji pakietów runtime.
Wersja docelowa: Windows 10/11 x64.

Sterowanie: W/S/D lub strzałki, wybory zgodnie z tekstem na ekranie,
F11 — pełny ekran, Esc — wyjście (w podmenu: powrót).

Menu ma trzy przyciski: Start, Język i Zakończenia. Można je kliknąć myszą
lub wybierać strzałkami/WASD i Enterem; działają też klawisze 1/2/3.
Tab zawsze przesuwa zaznaczenie w dół; dół i góra listy zapętlają się.
Zwykły przycisk jest biały z czarnym tekstem. Zaznaczony ma czarne tło,
biały tekst i białą ramkę. Przytrzymanie D przez 2 sekundy w głównym menu
resetuje odkryte zakończenia i historię przeczytanych tekstów, zachowując język.
Po obejrzeniu zakończenia przycisk powrotu prowadzi do menu. Każda nowa
rozgrywka resetuje zdrowie, przedmioty, pozycję i liczniki wydarzeń.

Domyślny język przy pierwszym uruchomieniu to angielski. Wybór języka
obejmuje całą fabułę i interfejs. Wybrany język, odkryte zakończenia
i historia przeczytanych tekstów zapisują się w
`%LOCALAPPDATA%\TheGra\progress.dat`, poza katalogiem projektu.
Po ponownym uruchomieniu pojawia się menu, a Start zaczyna nową grę.
Plik nie zawiera pozycji, przedmiotów, zdrowia ani miejsca w dialogu.
Nieodkryte zakończenia są ukryte w galerii.
W galerii można zaznaczać wszystkie dziewięć pozycji strzałkami, WASD lub
Tabem. Enter, spacja, kliknięcie albo cyfra 1–9 otwiera podpowiedź danego
finału, także nieodkrytego. Nazwy nieodkrytych finałów pozostają ukryte.
Esc lub przycisk Powrót wraca do listy, zachowując zaznaczenie.

Kliknięcie myszą przechodzi do następnego tekstu. D przy przeczytanym
tekście włącza pomijanie kolejnych znanych tekstów. Nowy tekst, wybór,
wymiana przedmiotu lub wybór ruchu zatrzymuje pomijanie. Skutki zdarzeń
(obrażenia, nagrody i zmiany ekwipunku) nadal wykonuje oryginalny kod gry.

Port renderuje oryginalną siatkę znaków w oknie Win32/GDI, używa Unicode
i dobiera wielkość czcionki do okna bez rozciągania bitmapy. Siatka ma
132 kolumny i 35 wierszy, a najdłuższe dialogi zawijają się do kolejnego
wiersza. Kolory są nasycone, a wysokość komórek uwzględnia pełną wysokość
czcionki oraz margines na akcenty i dolne części liter.
Komórki zachowują proporcję szerokość:wysokość 1:2 przy każdym rozmiarze
okna, dzięki czemu panele życia i przedmiotu pozostają kwadratowe.
Rozmiar okna i czcionki pozostaje taki sam między ekranami. Mniejsze
widoki menu i zakończeń są centrowane we wspólnym obszarze renderowania.
Zmiana rozmiaru następuje wyłącznie na życzenie gracza (ramka okna lub F11).

## Kompilowanie i paczka na itch.io

Uruchom w PowerShell:

```powershell
.\build-windows.ps1
```

Skrypt pobiera przenośny kompilator Zig 0.13.0 z oficjalnej strony,
sprawdza SHA-256, kompiluje kod C++ i tworzy:

- `gra.exe` — samodzielną grę;
- `dist/The_Gra_2.0_Windows.zip` — paczkę z grą i instrukcją dla gracza.

Pierwsze budowanie wymaga internetu. Kolejne korzystają z lokalnego
kompilatora w `.tools`. Można też wskazać własny kompilator Zig:
`./build-windows.ps1 -ZigPath C:\narzedzia\zig.exe`.

Na stronie projektu itch.io należy przesłać ZIP jako wersję dla Windows,
a jako plik uruchamiany wybrać `gra.exe`. Publikację wykonuje autor.
Paczka używa zamkniętej listy plików: wyłącznie EXE i instrukcja. Nie kopiuje
danych z AppData. `.gitignore` wyklucza zapisy i wszystkie dane testowe
w `.tools`; osobisty postęp nie jest częścią repozytorium ani wydania.

## Linux

Warstwa `terminal.h` wybiera oryginalne ncurses poza Windows.
Kompilacja z zainstalowanymi nagłówkami ncursesw:

```sh
g++ main.cpp -std=c++17 -lncursesw -o gra.bin
./gra.bin
```

## Pliki portu

`windows/terminal_win32.h` implementuje używane przez grę wywołania curses,
`windows/entry.cpp` zawiera punkt wejścia aplikacji Windows.
`menu.h` obsługuje menu, `profile.h` zapis odkryć i języka, a `language.h`
lokalizację. Słownik angielski znajduje się w `locales/en.json` oraz
w wygenerowanym nagłówku `locales/en.generated.h`, dołączanym do EXE.
Nie trzeba dostarczać osobnych plików z tłumaczeniami graczowi.
