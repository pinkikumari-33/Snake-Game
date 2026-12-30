# SnakeIQ

SnakeIQ is an interactive Snake game powered by a C++ game engine and a Node.js backend. It includes multiple pathfinding strategies, automated gameplay, and a race mode.

## Features

- **C++ Game Engine:** Handles game logic, movement, collision detection, and game state.
- **AI Pathfinding:** Implements BFS, A*, Dijkstra-style search, and loop-based navigation.
- **Automated Gameplay:** Allows the AI to calculate and execute moves.
- **Race Mode:** Supports controlled race simulations using configurable seeds and moves.
- **Interactive Web Interface:** Provides browser-based gameplay and race visualization.
- **Backend Integration:** Uses Node.js and Express to connect the frontend with the C++ engine.
- **Analytics:** Includes a dedicated analytics service.
- **Testing:** Includes API and C++ engine test files.

## Tech Stack

- **Languages:** C++, JavaScript, HTML, CSS
- **Backend:** Node.js, Express.js
- **AI Algorithms:** BFS, A*, Dijkstra-style search, loop-based navigation
- **Testing:** Node.js test runner, C++ tests
  
## Demo Images

### SnakeIQ Gameplay

<table>
  <tr>
    <th colspan="2">Normal Gameplay</th>
  </tr>
  <tr>
    <td width="50%">
      <img src="https://github.com/user-attachments/assets/3eddccff-f995-44ba-97e4-a6de28a649a0" width="100%" />
    </td>
    <td width="50%">
      <img src="https://github.com/user-attachments/assets/f1018ea7-4262-49e7-b87d-422f3ab2ea4a" width="100%" />
    </td>
  </tr>
  <tr>
    <th colspan="2">Algorithmic Race</th>
  </tr>
  <tr>
    <td width="50%">
      <img src="https://github.com/user-attachments/assets/60b209b2-f72c-4d92-a634-c594171ec18d" width="100%" />
    </td>
    <td width="50%">
      <img src="https://github.com/user-attachments/assets/87b8c8c6-d446-48ba-a59a-1bb33eb8f88c" width="100%" />
    </td>
  </tr>
</table>




https://github.com/user-attachments/assets/40fe401a-85d2-48fe-8c39-9ab9a4c395ff



## Project Structure

```text
SnakeIQ/
├── AI.cpp
├── AI.h
├── Snake.cpp
├── Snake.h
├── Fruit.cpp
├── Fruit.h
├── GameEngine.cpp
├── GameEngine.h
├── Race.cpp
├── Race.h
├── Point.h
├── engine_main.cpp
├── public/
│   ├── app.js
│   ├── index.html
│   ├── race.html
│   ├── race.js
│   └── style.css
├── server/
│   ├── app.js
│   ├── server.js
│   ├── controllers/
│   ├── routes/
│   └── services/
├── tests/
│   ├── api.test.js
│   └── test_engine.cpp
├── package.json
└── package-lock.json
```

## Getting Started

### Prerequisites

- Node.js and npm
- A C++ compiler supporting C++11
- Git

### Installation

Clone the repository:

```bash
git clone https://github.com/pinkikumari-33/Snake-Game.git
cd Snake-Game/SnakeIQ
```

Install dependencies:

```bash
npm install
```

### Build the C++ Engine

```bash
npm run build
```

### Start the Application

```bash
npm start
```

Open the application in your browser:

```text
http://localhost:3000
```

**Note:** Build the C++ engine before starting the backend.

## Testing

Run the API tests:

```bash
npm test
```

The `tests/` directory also contains a C++ engine test file.

## API

| Endpoint | Description |
|---|---|
| `/api/game` | Game-related API routes |
| `/api/race/step` | Executes or resets race simulation steps |

## Author

**Pinki Kumari**
