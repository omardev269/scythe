# scythe

The runtime calls `start_game`, `update_game`, and `end_game` directly.
`update_game` returns false to end the game. The minimal implementation is
currently in `runtime\src\game.cpp` and checks the window for close requests.
Game code can access the runtime window, graphics device, and frame delta through
`common\runtime\exposition.h`.
