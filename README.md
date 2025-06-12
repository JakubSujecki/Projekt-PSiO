# Projekt-PSiO
Klasa Button

Klasa Button odpowiada za tworzenie i obsługę przycisków w interfejsie gry.

Najważniejsze funkcje:

- Button(label, size, position)– tworzy nowy przycisk z podanym napisem, rozmiarem i pozycją.
- void draw(window) – rysuje przycisk (kształt i tekst) na ekranie.
- void update(window) – sprawdza pozycję myszy i zmienia kolor przycisku po najechaniu.
- bool isMouseOver(window) – sprawdza, czy kursor znajduje się nad przyciskiem.
- bool isClicked(event, window) – sprawdza, czy użytkownik kliknął w przycisk.
- void setSelected(bool) – zmienia kolor przycisku w zależności od tego, czy jest zaznaczony.
- static bool loadGlobalFont(path) – ładuje czcionkę i przypisuje ją globalnie wszystkim przyciskom.

Przyciski mają stałą czcionkę (PressStart2P), domyślny ciemnoszary kolor i efekt podświetlenia po najechaniu.

 Klasa Difficulty_level

Klasa Difficulty_level odpowiada za ustawienie parametrów przeciwników na podstawie wybranego poziomu trudności.

Najważniejsze funkcje:

- Difficulty_level() – konstruktor klasy.
- getSettings(Difficulty level) – zwraca strukturę DifficultySettings z liczbą przeciwników, ich życiem, obrażeniami i zasięgiem, zależnie od poziomu trudności

Klasa Map_Loader

Klasa Map_Loader odpowiada za wczytywanie, skalowanie i rysowanie mapy z pliku tekstowego oraz sprawdzanie, czy dane pole jest przechodnie.

Najważniejsze funkcje:

- Map_Loader() – konstruktor klasy.
- loadMap(nazwa) – wczytuje mapę z pliku tekstowego i tworzy odpowiednie kafelki na podstawie znaków.
- draw(window) – rysuje całą mapę na podanym oknie.
- isWalkable(x, y) – sprawdza, czy pole o współrzędnych (x, y) jest przechodnie.
- getMapWidth() – zwraca szerokość mapy w polach.
- getMapHeight() – zwraca wysokość mapy w polach.
- getTileScaleX() – zwraca skalę kafelków w osi X.
- getTileScaleY() – zwraca skalę kafelków w osi Y.

Klasa Unit

Klasa Unit jest bazową klasą wszystkich jednostek w grze. Odpowiada za ich statystyki, ruch, atak oraz animacje.

Najważniejsze funkcje:

- Unit() – domyślny konstruktor jednostki.
- Unit(int hp, int damage, int range, int owner) – konstruktor ustawiający życie, obrażenia, zasięg i właściciela jednostki.
- ~Unit() – destruktor klasy.
- getHp() / setHp(newHp) – pobiera lub ustawia wartość życia jednostki.
- getDamage() / setDamage(newDamage) – pobiera lub ustawia obrażenia.
- getRange() / setRange(newRange) – pobiera lub ustawia zasięg ataku.
- isDead() – sprawdza, czy jednostka nie żyje.
- isInRange(target) – sprawdza, czy inna jednostka jest w zasięgu.
- canAttack(target) – sprawdza, czy jednostka może zaatakować inny cel.
- attack(target) – wykonuje atak na wskazaną jednostkę.
- move(dx, dy, mapWidth, mapHeight, skala_x, skala_y) – porusza jednostkę po mapie.
- getBoardPosition() / setBoardPosition(pos, skala_x, skala_y) – pobiera lub ustawia pozycję jednostki na mapie.
- update(deltaTime) – aktualizuje animacje jednostki (ruch, atak, śmierć).
- die() – uruchamia animację śmierci.
- startAttackAnimation() – uruchamia animację ataku.
- getType() – metoda czysto wirtualna zwracająca typ jednostki (np. "Knight", "Archer").

Klasy Archer, Knight, Mage, Enemy

Te cztery klasy reprezentują konkretne typy jednostek w grze. Wszystkie dziedziczą po klasie Unit i różnią się statystykami, 
animacjami oraz logiką ataku.

Najważniejsze funkcje:

- Archer() – konstruktor ładowujący tekstury oraz ustawiający domyślne statystyki dla łucznika.
- Knight() – konstruktor ładowujący tekstury oraz ustawiający domyślne statystyki dla rycerza.
- Mage() – konstruktor ładowujący tekstury oraz ustawiający domyślne statystyki dla maga.
- Enemy() – konstruktor ładowujący tekstury oraz ustawiający domyślne statystyki dla wroga.

- Archer::canAttack(target) – sprawdza, czy cel to Enemy i czy znajduje się w zasięgu.
- Knight::canAttack(target) – sprawdza, czy cel to Enemy i czy znajduje się w zasięgu.
- Mage::canAttack(target) – sprawdza, czy cel to Enemy i czy znajduje się w zasięgu.
- Enemy::canAttack(target) – sprawdza, czy cel to Archer, Mage lub Knight i czy znajduje się w zasięgu.

- attack(target) – odejmuje przeciwnikowi punkty życia zgodnie z obrażeniami jednostki.
- getType() – zwraca nazwę typu jednostki jako string (np. "Knight", "Enemy").

Każda jednostka ma własne zestawy animacji: ruchu, ataku i śmierci, ładowane z plików graficznych.

Klasa Game

Klasa Game zarządza całym przebiegiem gry – odpowiada za logikę menu, wybór mapy i poziomu trudności, 
rysowanie, tury gracza i przeciwników, a także zapisywanie stanu gry i wyników.

Najważniejsze funkcje:

- Game() – konstruktor, tworzy okno gry i inicjalizuje elementy.
- run() – główna pętla gry.
- change_map(nazwa) – ładuje nową mapę na podstawie nazwy pliku.
- checkGameEnd() – sprawdza, czy gra została wygrana lub przegrana.
- saveGame() / loadGame() – zapisuje i wczytuje stan gry z pliku.
- saveScores() / loadScores() – zapisuje i wczytuje wyniki (wygrane i przegrane).
- createMainMenu() – tworzy przyciski menu głównego.
- drawMainMenu() – rysuje menu główne.
- handleMenuEvents(event) – obsługuje kliknięcia w menu głównym.
- createMapAndDifficultyMenu() – tworzy interfejs wyboru mapy i poziomu trudności.
- drawMapAndDifficultyMenu() – rysuje menu wyboru mapy i trudności.
- handleMapAndDifficultyEvents(event) – obsługuje zdarzenia z ekranu wyboru mapy/trudności.
- drawScoreboard() – rysuje ekran z wygranymi i przegranymi.
- drawInstruction() – rysuje ekran z instrukcją.
- drawAttackTargets(window, attacker, units, skala_x, skala_y) – podświetla możliwe cele ataku.
- processEnemyTurn() – wykonuje ruchy przeciwników.

Gra posiada kilka stanów menu (`MainMenu`, `MapAndDifficultySelect`, `InGame`, `Scoreboard`, `Instruction`) 
i stan rozgrywki (`Playing`, `Victory`, `Defeat`). Przechowuje także informacje o bonusach na mapie, jednostkach i wynikach gracza.





Autorzy tekstur:
Anokolisa
Butter Milk
Pipoya




