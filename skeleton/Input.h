#pragma once

// 0-255: normal keys. 256 and up: special keys (arrows)
inline bool* keyStates() { static bool keys[512] = {}; return keys; }