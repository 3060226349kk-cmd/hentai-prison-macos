// port_config.h — Hentai Prison (HENPRI v1.0.2) settings for the shared
// artemis-compat macOS host (engine/src/host/port_app.mm).
#pragma once

#define PORT_TITLE                "Hentai Prison"
#define PORT_TITLE_QUOTED         "《Hentai Prison》"
#define PORT_EXEC_NAME            "HENPRI"
#define PORT_PREF_GAME_DIR        "HenpriGameDirectory"
#define PORT_PREF_LIMIT60         "HenpriLimit60FPS"
#define PORT_SUPPORT_DIR          "Hentai Prison"      // keeps the existing save home
#define PORT_SAVE_SUBDIR          "savedata"           // existing folder name, unchanged
#define PORT_HOME_ENV             "HENPRI_HOME"
#define PORT_GAME_DIR_ENV         "HENPRI_GAME_DIR"
#define PORT_DEFAULT_GAME_DIR_REL "Projects/Gal/HentaiPrison/game"   // under $HOME
#define PORT_PACK_HINT            "HENPRI.pfs 与分卷"
#define PORT_STAGE_W              1600
#define PORT_STAGE_H              900

#define PORT_PC_SAVE_REL          "_saves/savedata"
#define PORT_PC_SAVE_LABEL        "PC 版"

// Full-CG whitelist unlock: only g.script from this BOWG is imported; save
// slots (save0001.dat) and settings (system.dat / g.config) are never touched.
#define PORT_HAS_CG_UNLOCK        1
#define PORT_CG_UNLOCK_REL        "_saves/全CG存档/saveg.dat"

#define PORT_MANUAL1_REL          ""
#define PORT_MANUAL1_TITLE        ""
#define PORT_MANUAL1_MENU         ""
#define PORT_MANUAL1_CP932        NO
#define PORT_MANUAL2_REL          ""
#define PORT_MANUAL2_TITLE        ""
#define PORT_MANUAL2_MENU         ""
#define PORT_MANUAL2_CP932        NO

// Physical macOS keyCode -> Windows VK, aligned with the Qruppo
// system/table/list_windows.tbl advkey.def bindings (identical in NUKITASHI
// and Hentai Prison): Esc=CONFIG/EXIT (27) is distinct from Backspace (8).
static inline int PortKeyCodeForPhysicalKey(unsigned short keyCode) {
    switch (keyCode) {
        case 53:  return 27;  // Escape -> CONFIG / EXIT
        case 51:  return 8;   // Backspace -> CANCEL
        case 36:              // Return -> CLICK
        case 76:  return 13;  // Keypad Enter -> CLICK
        case 49:  return 32;  // Space -> MWOFF
        case 0:   return 65;  // A -> AUTO
        case 15:  return 82;  // R -> BACKLOG
        case 1:   return 83;  // S -> SKIP
        case 9:   return 86;  // V -> VOICE replay
        case 13:  return 87;  // W -> MENU
        case 6:   return 90;  // Z -> confirm
        case 7:   return 88;  // X -> CANCEL
        case 115: return 36;  // Home
        case 119: return 35;  // End
        case 116: return 33;  // PageUp -> BACKLOG
        case 121: return 34;  // PageDown -> CLICK
        case 123: return 37;  // Left
        case 124: return 39;  // Right
        case 125: return 40;  // Down
        case 126: return 38;  // Up
        case 59:              // Left Control -> force skip
        case 62:  return 17;  // Right Control -> force skip
        case 122: return 112; // F1 -> QSAVE
        case 120: return 113; // F2 -> QLOAD
        case 99:  return 114; // F3
        case 118: return 115; // F4
        case 96:  return 116; // F5
        case 97:  return 117; // F6
        case 98:  return 118; // F7
        case 100: return 119; // F8
        case 101: return 120; // F9
        case 109: return 121; // F10
        case 103: return 122; // F11
        case 111: return 123; // F12
        default:  return 0;
    }
}
