// Compile the SquareLine export in ui/ as C. Arduino only automatically
// compiles sources in the sketch root and src/, so this file includes them.
// Keep the exported files in ui/; do not also copy them into src/.
// Add an include here if a future export adds a screen, image, font or event C file.
#include "ui/ui.c"
#include "ui/ui_Main.c"
#include "ui/ui_helpers.c"
#include "ui/ui_comp.c"
#include "ui/ui_comp_hook.c"
#include "ui/ui_comp_btntestclick.c"
