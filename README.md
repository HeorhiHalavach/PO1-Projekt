# Student Assistant — a desktop planner for university life

A native Windows/Linux/macOS desktop app that keeps one semester in one place: lectures,
labs, tutorials, projects and homework — each with its own fields, a done/not-done state
and a grade. Written in **C++17 with wxWidgets** for the *Object-Oriented Programming 1*
course at Kielce University of Technology.

The exercise was polymorphism, so the whole app is built around one abstract base class
and five concrete event types. Nothing in the GUI or the storage layer knows which type it
is holding.

---

## The design in one picture

```mermaid
classDiagram
    class Event {
        <<abstract>>
        #string title
        #string date
        #bool isDone
        #string grade
        +GetEventType()* string
        +SetDone(bool)
        +SetGrade(string)
    }
    class Wyklad {
        -string sala
        -string wykladowca
    }
    class Laboratorium {
        -string sala
        -string prowadzacy
    }
    class Cwiczenia {
        -string sala
        -string temat
    }
    class Projekt {
        -string terminOddania
        -string technologia
    }
    class PracaDomowa {
        -string terminOddania
        -string przedmiot
    }
    class EventManager {
        -vector~Event*~ events
        -string filename
        +AddEvent(Event*)
        +DeleteEvent(size_t)
        +SortEventsByDate()
        +SaveToFile()
        +LoadFromFile()
    }
    class MainFrame {
        -EventManager* eventManager
        -wxListView* listView
        -wxScrolledWindow* sidebarScroll
    }
    Event <|-- Wyklad
    Event <|-- Laboratorium
    Event <|-- Cwiczenia
    Event <|-- Projekt
    Event <|-- PracaDomowa
    EventManager o-- Event : owns
    MainFrame --> EventManager
```

`EventManager` stores `Event*` and owns their lifetime — its destructor frees every object,
which is the part of this exercise that actually bites. `LoadFromFile()` is the interesting
half: it reads the CSV line by line and **reconstructs the right subclass** from the type
column, so polymorphism has to survive a round trip through a text file.

---

## What it does

| Feature | Detail |
|---|---|
| Five event types | lecture, lab, tutorial, project, homework — each with its own extra fields |
| Add / delete | dialog with **labels that change** with the selected type |
| Mark as done + grade | a finished event carries the grade it earned |
| Sort by date | ascending, with finished events pushed to the end of the list |
| Sidebar: next 7 days | scrollable panel, so "what is coming" is visible without reading the table |
| Status bar statistics | how much of the semester is actually closed |
| Details on double-click | full record of one event in its own dialog |
| Persistence | plain CSV, written on change — no database, no setup |

---

## Build

The Makefile handles both platforms; pick your side.

### Windows (MinGW-w64 + wxWidgets)

Needs `g++`, `make` and a wxWidgets build for MinGW. The Makefile expects wxWidgets
headers and `lib/gcc_lib` under `C:/` — change `WX_DIR` at the top if yours lives
elsewhere.

```bash
make
student_assistant.exe
```

### Linux / macOS

Needs `g++`, `make` and wxWidgets with `wx-config` on the `PATH`
(Debian/Ubuntu: `sudo apt install libwxgtk3.2-dev`; macOS: `brew install wxwidgets`).

```bash
make
./student_assistant
```

`make clean` removes the binary.

---

## Data

Events live in `events.csv` next to the binary, semicolon-separated, one line per event:

```
type ; title ; date ; done ; grade ; field1 ; field2
```

The last two columns mean different things per type — that is how one flat file stores five
different classes. For a lecture they are room and lecturer; for a project, the deadline and
the technology. For example:

```csv
Wyklad;Analiza matematyczna;2026-06-15;0;;C11;Kowalski
Laboratorium;Programowanie 2;2026-06-15;1;4;A12;Nowak
Projekt;Student Assistant;2026-06-16;1;5;16.06.2026;C++/wxWidgets
```

The file is rewritten in full on every change and stays hand-editable —
that was the point of choosing CSV over a database for a one-semester tool.

---

## API documentation

Every class and method carries Doxygen comments (in Polish, the language of the course):

```bash
doxygen Doxyfile
```

Open `docs/html/index.html`. The generated output is deliberately **not** committed — it is
140 files of HTML that would bury ten files of C++.

---

## Credits

A pair project with **Vladyslav Hryhoriev** ([@vhryhoriev](https://github.com/vhryhoriev)).

---

## Honest limits

It is coursework, and it shows where coursework always shows:

- **dates are strings.** The comparator parses exactly two shapes — `YYYY-MM-DD` and
  `DD.MM.YYYY` — and anything else silently becomes `0/0/0` and sorts to the top. Worse,
  `std::stoi` runs without a `try`, so a hand-edited line like `20xx-06-15` throws instead
  of being rejected. A real fix is a date type, not another `if`;
- **saving switches on a type string and `static_cast`s.** It works, but it is the one place
  where the polymorphism is faked: a virtual `Serialize()` on `Event` would delete the whole
  chain of `else if`, and adding a sixth event type today means editing two functions
  instead of one class;
- **CSV instead of a database.** Two copies of the app running at once would overwrite each
  other; for one student on one laptop that never happens;
- **raw `Event*` instead of `unique_ptr`.** Manual ownership was the assignment; in real
  code the vector would hold smart pointers and the destructor would disappear;
- **the Windows build path is hard-coded** to `C:/` and needs editing on any other setup;
- **no tests.** The CSV round trip — save five types, load them back, check the subclasses
  came back right — is exactly what a test should pin, and it is not pinned.
