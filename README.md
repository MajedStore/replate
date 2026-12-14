# Replate — Food Rescue and Sharing Network

*Give food a second chance.* — Gıda Kurtarma ve Paylaşım Ağı

Replate is an academic prototype for a **Data Structures (Veri Yapıları)** course.
It moves surplus food from restaurants, markets and bakeries to charities, food banks
and individuals before the food becomes unsafe. Every data structure and algorithm
is written by hand in **C++17**; the web page (in Turkish) only displays what the
C++ server computes.

## Problem

Restaurants, markets and bakeries throw away edible food every day because they have
no simple way to find someone who needs it *in time*. Prepared food is only safe for
a few hours, so the order in which donations are handled and the route used for
delivery both matter.

## Solution

| Need | Data structure / algorithm |
|---|---|
| Keep every donation (also expired and distributed ones), search and filter them | Singly linked list |
| Handle the food that expires first, first | Priority queue (sorted linked list) |
| Treat beneficiaries fairly, first come first served | FIFO queue (linked) |
| Undo a wrong add / edit / delete | Array-based stack (100 actions) |
| Model the roads between locations | Graph, adjacency matrix |
| Find the shortest delivery route | Dijkstra, O(V²) |
| Decide who gets what | Greedy matching |

## Technologies

* **C++17**, written in a simple introductory style: classes and structs, ordinary
  arrays, pointers with `new`/`delete`, loops and `if`/`else`, `string`, `iostream`
  and `fstream`. No STL containers or algorithms (`vector`, `list`, `queue`,
  `stack`, `map`, `sort`, ...), no templates, lambdas, `auto`, smart pointers or
  ternary operators in the academic code.
* **cpp-httplib** (`backend/libraries/httplib.h`) - local HTTP server bound to
  `127.0.0.1`, serves the web page and the JSON API. Used only in `WebServer.cpp`.
* **nlohmann/json** (`backend/libraries/json.hpp`) - reads and writes JSON for the
  API. Used only in `WebServer.cpp`.
* **HTML5 + CSS3 + vanilla JavaScript** — no framework, no CDN, works offline
* **Plain text files** (`data/*.txt`, `|`-separated) — persistence, no database

## Requirements and installation

* Windows 10/11
* A C++17 compiler: **g++ (MinGW-w64)** 9 or newer in `PATH`
  (for example `scoop install gcc`, or MSYS2 `pacman -S mingw-w64-ucrt-x86_64-gcc`)

Check the compiler:

```
g++ --version
```

## Running

Double-click **`start.bat`** (or run it from a terminal in the project folder).

1. If `backend\replate.exe` does not exist, it is compiled with `build.bat`
   (takes about a minute the first time).
2. The server starts on **http://127.0.0.1:8080** and the browser opens.
3. Close the window (or press `Ctrl+C`) to stop the server.

Other commands:

```
build.bat          rem compile the server only
build.bat test     rem compile and run the console tests (102 checks)
backend\replate.exe 9090   rem run on another port (start from the project folder)
```

The server must be started **from the project folder**, because it reads
`data\` and serves `frontend\` with relative paths. `start.bat` does this for you.

The server **never creates data by itself**. If the data files are missing or
empty, it starts with no records and the page shows a notice. To create demo data,
close the server and run `generate_data.bat` (it runs `backend\replate.exe --demo-data`).
It writes the demo files only when the `data` folder has **no records at all**; if any
record exists, nothing is changed. It also refuses to run while the server is running,
because the running server would overwrite the new files with its own memory.
If only some files exist, the existing records are loaded and kept; a missing file
simply means "no records of that kind". The demo deadlines are relative to the
current time, so press **"Demo Verisini Sıfırla"** (Veri Yapıları section, top right) before a
presentation to get fresh, predictable scenarios. Reset first **copies the current
files** to `data/backup_<time>_<name>.txt`, so no record is lost silently.

## User interface

The web page has an entry screen and two role panels. There is no login, password or
registration: inside a panel the user picks a *demo identity* in the top bar, which is
simply one donor place or receiver place of the graph. The choice is remembered in the
browser and is always visible; **Panel Değiştir** goes back to the entry screen.

| Area | Pages | What it shows |
|---|---|---|
| Bağışçı Paneli | Ana Sayfa, Bağış Ekle, Bağışlarım, Gelen Talepler, Dağıtımlarım | own donations (reserved portions shown; edit/delete locked while a request waits), the requests made for this donor's donations in queue order (individuals are not named), own distributions with a route map; "Dağıtımı Başlat" distributes only this donor's food |
| Talep Sahibi Paneli | Mevcut Gıdalar, Taleplerim, Teslimatlarım | the food that can be requested right now; "Talep Et" asks only for the number of portions; own requests with status and queue position; cancel; "Teslim Aldım" confirms a delivery |
| Veri Yapıları | Veri Yapıları, Ulaşım Ağı, Sistem Geneli Dağıtım | live contents of every structure, graph + adjacency matrix + Dijkstra, distribution for all donors, demo reset |

Both panels use the same server and the same data files; every page change reloads the
data. The panels only *filter* the server's answers by the selected location (for
example requests with the same `locationId`). Matching, queue order, priority and
routes are always computed in C++. A fully allocated request is shown as
"Atandı · Teslimat Bekleniyor" until the receiver confirms every delivery.

## Project structure

```
Replate/
├── start.bat             start the application
├── build.bat             compile server / tests
├── generate_data.bat     create demo data when data/ has no records
├── README.md
├── SUNUM_REHBERI.md      short presentation guide (Turkish)
├── backend/
│   ├── main.cpp          entry point; includes all other .cpp files (single translation unit)
│   ├── Models.cpp        constants and structs (Donation, FoodRequest, Location, Distribution)
│   ├── LinkedList.cpp    singly linked list of donations
│   ├── Queue.cpp         FIFO queue of requests
│   ├── PriorityQueue.cpp sorted linked list (deadline order)
│   ├── Stack.cpp         array stack for undo
│   ├── Graph.cpp         adjacency matrix + Dijkstra
│   ├── FoodMatching.cpp  all program data + greedy matching
│   ├── FileManager.cpp   load/save text files, demo data
│   ├── WebServer.cpp     HTTP + JSON only (API handlers, lock, startup)
│   ├── tests.cpp         console tests (academic files only, no web code)
│   └── libraries/
│       ├── httplib.h     third-party, MIT
│       └── json.hpp      third-party, MIT
├── frontend/
│   ├── index.html        entry screen, two role panels, Veri Yapıları section (hash navigation)
│   ├── style.css
│   ├── app.js            API calls and drawing (SVG)
│   └── assets/           replate-logo.svg (logo + favicon), hero.jpg (currently unused), CREDITS.txt
└── data/                 donations.txt, requests.txt, locations.txt, roads.txt, distributions.txt
```

## How the C++ code is organised

The C++ source files contain **no comments**. All explanations are kept in this
README, so the code stays short and the description lives in one place.

* There are **no custom header files**. Each data structure is written completely
  (struct or class, variables and function bodies) in its own `.cpp` file.
* The program is compiled as **one translation unit**: only `main.cpp` (or
  `tests.cpp`) is given to the compiler, and it `#include`s the other `.cpp` files
  in order: `Models -> LinkedList -> Queue -> PriorityQueue -> Stack -> Graph ->
  FoodMatching -> FileManager -> WebServer`. Every file has an include guard
  (`#ifndef LINKEDLIST_CPP ...`), so nothing is defined twice.
  Do **not** compile all `.cpp` files together (`g++ *.cpp`); use `build.bat`, or:

  ```
  g++ -std=c++17 -o backend\replate.exe backend\main.cpp -lws2_32
  g++ -std=c++17 -o backend\tests.exe backend\tests.cpp
  ```
* `main.cpp` includes the two libraries (`httplib.h`, `json.hpp`) **first**, because
  the Windows headers inside `httplib.h` clash with `using namespace std;`
  (`std::byte`) if they come after it.
* Only basic C++ is used: structs, classes, pointers, fixed-size arrays, loops and
  `if/else`. No STL containers, templates, lambdas, `auto` or smart pointers.
* The academic files never use HTTP or JSON. `WebServer.cpp` is the only file that
  knows about the web: it calls the data structure functions, turns the results
  into JSON (with the field names the page expects, e.g. `donor` -> `donorName`),
  and formats times for display.

### What each file contains

| File | Contents |
|---|---|
| `Models.cpp` | constants (`MAX_LOCATIONS`, `NO_EDGE`, ...), small input checks, the Turkish text helpers `lowerText` and `containsText`, and the structs `Donation`, `FoodRequest`, `Location`, `Distribution` |
| `LinkedList.cpp` | `DonationNode` + class `LinkedList` |
| `Queue.cpp` | `RequestNode` + class `Queue` |
| `PriorityQueue.cpp` | `PriorityNode` + class `PriorityQueue` |
| `Stack.cpp` | `Action` + class `Stack` (array) |
| `Graph.cpp` | class `Graph` (adjacency matrix) + `dijkstra` |
| `FoodMatching.cpp` | struct `Replate` (all program data), `removeExpired`, `distribute` |
| `FileManager.cpp` | `loadData`, `saveData`, `writeDemoData`, `generateDemoData` |
| `WebServer.cpp` | HTTP handlers, JSON conversion, time formatting, the mutex |
| `main.cpp` | includes everything, reads the port, starts the server |
| `tests.cpp` | console tests for the academic files (no web code) |

## Data structures

### Singly linked list — `LinkedList.cpp`
`DonationNode { Donation data; DonationNode* next; }` with only `head` and `count`.
Stores **all** donations, including expired and fully distributed ones, so the
history is never lost.
Operations: `addDonation` (walks to the end and appends), `deleteDonation`
(head case, or finds the node before it), `findDonation`, `updateDonation`,
`search`, `displayDonations`, `getSize`, `getHead`, `clear`.
`search(text, category, status, result)` walks the list once from `head` and copies
every matching donation into a second `LinkedList`. The text match ignores
upper/lower case, including the Turkish letters (`lowerText` in `Models.cpp` turns
`İ` into `i`, `I` into `ı`, `Ş` into `ş`, ...), so the list class itself stays short. The search box and the two filters on the
"Bağışlarım" page (donor panel) call this function through `POST /api/donations/search`;
the page then only hides the donations of other donors.
There is no tail pointer; the "TAIL" label on the web page is the node whose `next` is NULL.

### FIFO queue — `Queue.cpp`
Linked queue with `front` and `rear` pointers holding `FoodRequest`s in arrival order.
Operations: `enqueue`, `dequeue`, `peek`, `isEmpty`, `getSize`, `removeById`,
`getFront`, `clear`.

The queue is used as a **real FIFO queue**: the program only takes requests from the
front (`dequeue`) and puts them at the rear (`enqueue`). To look at every request once
without losing the order, it does a *rotation*: with `n = getSize()`, it dequeues
`n` times and enqueues back every request that must stay. After the round the
waiting requests are in exactly the same relative order. A completed request is not
enqueued again; it goes to a second `Queue` used as history (status `Completed`).
`removeById` (cancel) uses the same rotation: the cancelled request is the only one
not enqueued back. A partially served request therefore **keeps its place**.

Every request belongs to one donation (`FoodRequest::donationId`): a beneficiary picks
a food from "Mevcut Gıdalar" instead of a category. A waiting request **reserves** its
`remaining` portions of that donation. The reservation is not stored anywhere; it is
computed by walking the queue (`reservedPortions` in `FoodMatching.cpp`). A donation
can be requested only up to `quantity - reserved` portions, so two beneficiaries can
never be promised the same food. Cancelling or closing a request removes it from the
queue, which releases its reservation automatically.

### Priority queue — `PriorityQueue.cpp`
A singly linked list kept **sorted by deadline**. Each node holds only the donation
`id` and its `deadline`; the full donation stays in the linked list.
`enqueue` walks past every node whose deadline is smaller **or equal**, so donations
with the same deadline keep their insertion order (the older one comes out first).
Operations: `enqueue` (sorted insert), `dequeue`, `peek` (returns -1 if empty),
`removeById`, `isEmpty`, `getFront`, `clear`.
Expired donations are removed from the priority queue but stay in the linked list
with status `Expired`.

### Stack — `Stack.cpp`
Array of 100 `Action { type, Donation donation, text }` with a `top` index
(`-1` = empty). Operations: `push`, `pop`, `peek`, `isEmpty`, `isFull`, `getSize`,
`clear`. It stores add / edit / delete actions on donations that were **not
distributed yet**. When the stack is full, `push` returns `false` and the action is
simply not saved (classic stack overflow check). Running a distribution clears the
stack: a completed distribution cannot be undone.

When the stack is full, the web page warns the user that this action cannot be
undone (the API returns `undoSaved: false`). The undo button is on the
donor panel's "Bağışlarım" page ("Son İşlemi Geri Al"). Only donation actions are
stored. `GET /api/donations` also returns `undoLocation` (the donor place of the
top action, read with `peek`), and `POST /api/undo` accepts an optional `locationId`:
a donor can only undo the top action if it is their own; the stack itself is unchanged.

Undo (`pop`) reverses the action: an *add* is deleted, an *edit* restores the old
copy, a *delete* adds the donation back. A restored donation goes back into the
priority queue only if its deadline has not passed; otherwise it is marked `Expired`.

### Graph — `Graph.cpp`
Undirected weighted graph, adjacency matrix `int matrix[30][30]` (`MAX_LOCATIONS = 30`),
weights in meters, `NO_EDGE = -1` means "no road" (also on the diagonal).
A location is stored at the row whose number is its id, and `bool used[30]` marks the
ids that exist, so locations can be loaded in any order and ids may have gaps.
`count` is the largest id + 1. Operations: `addVertex` (rejects an id outside 0..29
or one already used), `isValidVertex`, `addEdge` (also changes a weight),
`removeEdge`, `getDistance`, `getLocation`, `getCount`, `dijkstra`.
The "Veri Yapıları" page shows the matrix exactly as stored (`-1` included).

## Dijkstra's algorithm

`dijkstra(start, end, path[], length)` uses three arrays:

* `dist[i]` — best known distance from the start (starts at `INF`, start = 0)
* `visited[i]` — whether the shortest distance of `i` is final
* `prev[i]` — the vertex before `i` on the best path

Repeat V times: pick the unvisited vertex with the smallest distance (linear scan),
mark it visited, and relax all its neighbours by reading its matrix row.
The path is rebuilt by following `prev[]` from the end back to the start and
reversing it. Total time **O(V²)**, the natural cost with an adjacency matrix.
If the end is unreachable, the function returns `-1` and the page shows a warning.

## Greedy matching (`FoodMatching.cpp`)

```
removeExpired: while the front of the priority queue has passed its deadline,
               dequeue it, mark the donation Expired and close its waiting requests
               as Expired; every Assigned distribution whose food has expired
               becomes Expired and its request is closed as Expired
for each donation in priority-queue order (earliest deadline first),
    skipping donations of other donors when a donor location is given:
    n = number of requests in the queue
    repeat n times:
        r = dequeue()                              (position 1, 2, ... n)
        if the donation still has food and r.donationId is this donation:
            cold food, no refrigerator    -> explain NO_REFRIGERATION, r becomes Failed
            Dijkstra finds no route       -> explain UNREACHABLE, r becomes Failed
            delivery would be too late    -> explain TOO_LATE, r becomes Failed
            no room for more records      -> explain HISTORY_FULL
            otherwise: amount = min(donation quantity, r remaining)
                       create Distribution (status "Assigned") with distance and route ("0-7-5")
        r Failed           -> enqueue into history (its reservation is released)
        r still needs food -> enqueue(r)           (same relative order after the round)
        otherwise          -> status Completed, enqueue into history
    donation empty -> Distributed (removed from priority queue)
    some food used -> Partial
    no request for this donation at all -> explain NO_REQUEST (once)
```

Every request is dequeued and either enqueued back or moved to history exactly once
per donation, so no request is ever lost and the loop always ends after `n` steps.
Each (donation, request, reason) appears at most once in the results. If more than
300 result lines would be produced, the extra lines are counted (`lostResults`) and
the page tells the user; the assignments themselves are still saved.

Delivery time estimate: `10 minutes handling + distance / 333 m per minute`
(about 20 km/h), rounded up. Expired donations are removed before matching starts,
so they never appear in the result list. Every loop moves forward through a finite
list, so there are no infinite loops.
This is a **greedy** heuristic: it is simple, fair (FIFO) and explainable, but it is
**not guaranteed to be optimal** (for example it does not minimise total distance).

Distribution records start as **Assigned** (food is on the way) and become
**Delivered** when the user presses "Teslim Edildi". If the food's deadline passes
before delivery is confirmed, the record becomes **Expired** ("Süresi Geçti") and
confirming it is refused (HTTP 409). The request is closed with status `Expired`
("Gıda Artık Mevcut Değil"); a `Cancelled` request stays cancelled. The system never
gives the beneficiary a different food instead: the "Mevcut Gıdalar" page shows a
notice and the beneficiary can request another food. Because the record is now
`Expired`, this happens only once. A waiting request whose donation expired while the
server was stopped is closed the same way when the files are loaded.

Before a request is accepted (`POST /api/requests/add`), the server checks that the
donation is still Available/Partial, that `0 < quantity <= quantity - reserved`, that a
refrigerator exists for cold food, that the same beneficiary has no open request for
this donation, that Dijkstra finds a road, and that the food can arrive before its
deadline.

## Data files

All files are in `data/`, one record per line, fields separated by `|`.
Times are stored as plain **seconds** (`time(0)` values); the web page shows them as
`YYYY-MM-DD HH:MM`. Every change rewrites all five files.

| File | Fields |
|---|---|
| `locations.txt` | id, name, type, x, y |
| `roads.txt` | from, to, meters |
| `donations.txt` | id, donor, food, category, quantity, initial, location, deadline, storage, status |
| `requests.txt` | id, name, type, category, requested, remaining, location, created, fridge, status, donationId |
| `distributions.txt` | id, donationId, requestId, donor, receiver, quantity, distance, route, status, created |

`generate_data.bat` (or the reset button) creates the demo data: 12 locations, 18 roads,
12 donations, 9 requests, with deadlines relative to the current time.
An old request line with 10 fields (no donationId) is still loaded, with `donationId = -1`;
such a request is never matched and can be cancelled from the page.

### Validation while loading

Every line is checked before it is used; an invalid line is skipped and counted:

* locations: 5 fields, a name, x and y ≥ 0, a known type, an id in 0..29 not used before
* roads: 3 fields, two existing different locations, a positive distance
* donations: unique positive id, donor and food names, a known category,
  `0 ≤ quantity ≤ initial`, `initial > 0`, an existing location, a known storage and status
* requests: unique positive id, a name, a known beneficiary type and category,
  `0 ≤ remaining ≤ requested`, an existing location, fridge `0`/`1`, a known status
  (Pending/Partial need `remaining > 0`), donationId `-1` or an existing donation
* distributions: ids `1, 2, 3, ...` in order, an existing donation and request,
  quantity > 0, a known status

If any line was rejected, the original five files are first copied to
`data/backup_<time>_<name>.txt`, then the valid records are saved. The server
console and a yellow notice on the dashboard tell the user how many records were
skipped and where the backup is. Valid records are never thrown away.

## Tests

`build.bat test` compiles `tests.cpp` and runs **102 checks** on the linked list
(including search), queue (including FIFO order after rotation), priority queue
(including equal deadlines), stack (including a full stack), graph (ids out of order,
duplicate ids) and Dijkstra (reachable and unreachable), matching (order of partial
requests, reservations, each request getting only its own donation, donor isolation,
failed requests releasing their reservation), expired deliveries and requests for
expired food (closed, never replaced by other food, also after a restart), and
saving/loading files including the donationId link, invalid lines, a missing file and demo data generation (only when there is no data) (in a temporary `test_data/` folder that is removed afterwards).

## Complexity

n = donations, m = requests, V = locations (≤ 30)

| Structure | Operation | Time |
|---|---|---|
| Linked list | addDonation (walk to the end) | O(n) |
| Linked list | find / update / delete | O(n) |
| FIFO queue | enqueue / dequeue / peek | O(1) |
| FIFO queue | removeById (rotation) | O(m) |
| Linked list | search | O(n) |
| Priority queue | enqueue (sorted insert) | O(n) |
| Priority queue | dequeue / peek | O(1) |
| Priority queue | removeById | O(n) |
| Stack | push / pop / peek | O(1) |
| Graph | addEdge / removeEdge / getDistance | O(1) |
| Graph | dijkstra | O(V²) |
| Matching | distribute | O(n · (m · V² + n)) worst case |

Memory: graph O(MAX_LOCATIONS²), lists and queues O(n + m), stack O(100).

## API (used by the web page)

| Method | Path | Purpose |
|---|---|---|
| GET | /api/donations | linked list contents (each with `reserved` and `requestable` portions) + `canUndo`, `undoLocation` |
| POST | /api/donations/search | `LinkedList::search` with text, category, status |
| POST | /api/donations/add, /edit, /delete | change donations (pushes to stack); edit/delete refused while portions are reserved |
| POST | /api/undo | pop the stack and reverse the action (optional `locationId`) |
| GET | /api/requests | FIFO queue (with positions) + history; each request has `donationId`, `foodName`, `donorName`, `donorLocationId` |
| POST | /api/requests/add, /cancel | add: `{donationId, quantity, locationId, hasRefrigeration}` → validated, then enqueued; cancel removes it and releases the reservation |
| GET | /api/graph | locations, edges, adjacency matrix |
| POST | /api/graph/route | Dijkstra between two locations |
| POST | /api/graph/edge | add / change / remove a road |
| POST | /api/distribute | run greedy matching (optional `locationId` = one donor only) |
| GET | /api/distributions | distribution records |
| POST | /api/distributions/deliver | receiver confirms that the food arrived |
| GET | /api/statistics | totals + data-file notice |
| GET | /api/structures | raw contents of every structure |
| POST | /api/reset | back up the files, then regenerate demo data |

## Screenshots

To add screenshots to this README: start the app, open the entry screen, a few pages
of each panel and the Veri Yapıları section, press `Win + Shift + S`, save the images
into a `screenshots/` folder and link them here, e.g. `![Giriş](screenshots/entry.png)`.
The best moment for the distribution screenshot is right after pressing
"Dağıtımı Başlat" in the donor panel or "Tüm Bağışları Dağıt" following a demo reset.

## Limitations

* Academic prototype: single user, no login, runs only on `localhost`.
* The city is fictional; distances are entered by hand and travel time is a fixed
  20 km/h estimate, not real navigation.
* Greedy matching is not optimal; categories must match exactly.
* Fixed capacities: 30 locations, 100 undo actions, 500 distribution records.
* Text files are rewritten completely on every change (fine for small data).
* Times use the computer's local clock; demo deadlines are relative to the moment
  the demo data was created.

## Credits

* cpp-httplib — Yuji Hirose, MIT License
* nlohmann/json — Niels Lohmann, MIT License
* Dashboard photo — Wikimedia Commons, see `frontend/assets/CREDITS.txt` (CC BY-SA 4.0)
#   r e p l a t e  
 