### **Game Concept Document: Core Gameplay**

**Working Title:** _Project: Traderino_

A UI-based idle trading simulator where players grow their fortune by mastering procedurally generated markets from the desktop of a retro-style computer.

**Core Pillars:**

1.  **Diegetic Interface:** The game's entire experience is contained within a simulated computer operating system. Every menu and action is an "app" on a virtual desktop, creating a deep sense of immersion.
2.  **Market Mastery:** The central challenge is learning to read and react to dynamic, realistic stock charts to make profitable trades.
3.  **Compounding Growth:** The core loop is addictive and satisfying: use profits from trading to buy powerful upgrades, which in turn allow for even greater profits.

---

### **Core Gameplay Loop**

The player's goal is to increase their net worth through a simple, repeatable cycle:

1.  **Analyze:** The player watches the generated charts and news feed in the `MarketWatch.app` to identify potential trading opportunities.
2.  **Execute:** The player has the `TradeDeck.app` open on the side to open a `Long` (buy) or `Short` (sell) position on a chosen stock.
3.  **Manage:** The player monitors their open positions, deciding when to close them to secure a profit or cut a loss. They can also set automated `Take Profit`n ad `Stop Loss` orders.
4.  **Upgrade:** The player uses their accumulated profits in the `SystemUpgrades.app` to enhance their trading tools and unlock new capabilities. This loop then repeats with a more powerful setup.

---

### **Key Features & "Apps" (MVP)**

The base game will consist of the following essential applications on the virtual desktop.

**1. MarketWatch.app**

- **Function:** The primary tool for market analysis.
- **UI:** A clean window displaying a single stock's chart. A dropdown or tab system allows switching between unlocked stocks.
- **Features:**
  - **Dynamic Charts:** Displays procedurally generated price action (e.g., candlestick or line charts).
  - **News Ticker:** A scrolling banner at the bottom provides random, flavor-text news events that can subtly (or dramatically) influence market direction (e.g., "_Zeta Corp stock dips after CEO's controversial tweet_").

**2. TradeDeck.app**

- **Function:** The execution hub where all trading occurs.
- **UI:** A simple terminal-style interface.
- **Features:**
  - **Order Panel:** Clear `Buy` and `Sell` buttons. A field to input the position size (amount of money to invest).
  - **Positions List:** A list of all currently open trades. Each entry shows the stock, direction (Long/Short), entry price, current price, and unrealized profit/loss.
  - **Context Menu:** Clicking on an open position allows the player to `Close Position`, or set `Stop Loss` / `Take Profit` price levels.

**3. Wallet.app**

- **Function:** A straightforward display of the player's finances.
- **UI:** A minimalist window.
- **Features:**
  - **Cash Balance:** The liquid money available for trading.
  - **Portfolio Value:** The total value of all open positions.
  - **Net Worth:** The sum of Cash and Portfolio Value. This is the primary score/metric the player seeks to increase.

**4. SystemUpgrades.app**

- **Function:** The central progression system. Players spend their earned cash here.
- **UI:** A tree or list of available upgrades with their costs and descriptions.
- **Example Upgrades:**
  - **Tier 1 (Early Game):** Reduce trading fees, increase order execution speed.
  - **Tier 2 (Mid Game):** Unlock new exchanges with more volatile stocks, add basic analytical tools to `MarketWatch.app` (e.g., a simple moving average indicator).
  - **Tier 3 (Late Game):** Unlock new asset classes like "Cryptocurrency," purchase idle-income features that generate small amounts of cash while offline.

---

## Current Implementation Status

### Completed

- ✓ Desktop OS UI system with window management
- ✓ Taskbar with app launcher
- ✓ Window dragging and focus management
- ✓ State machine architecture
- ✓ App registration and lifecycle management
- ✓ MarketWatch.app (live price chart with 60-point history)
- ✓ Boot animation sequence
- ✓ Modern dark color scheme

### In Progress

- TradeDeck.app (order execution, position tracking)
- Wallet.app (financial overview)
- SystemUpgrades.app (progression system)

### Quick Start

**Build & Run:**

```bash
bash runMain.sh
```

The game boots into the MarketWatch app automatically. Click app names on the taskbar to open/close windows.

**Architecture:**

- See `docs/dev.md` for complete technical documentation
- Each app is a modular component with logic and rendering
- Uses Raylib for rendering
- Unity build system (compile only `main.c`)

### Project Structure

```
src/
├── common.h                  # Shared types
├── utils.c                   # UI rendering utilities
└── state/
    ├── state_manager.c/h    # State machine
    └── menu_state.c/h       # Desktop OS & all apps
main.c                        # Entry point & unity build
```

**Keyboard/Mouse Controls:**

- Click taskbar to open/close apps
- Drag windows by title bar
- Click X button to close window
- Click anywhere in a window to focus it
