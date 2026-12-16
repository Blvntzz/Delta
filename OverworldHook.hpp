#pragma once
#include <cstdint>

// Pokemon Black 2 (USA) Main RAM offsets (relative to 0x02000000)
constexpr uint32_t OFFSET_MAP_ID     = 0x0024F614;
constexpr uint32_t OFFSET_PLAYER_X   = 0x00253A88;
constexpr uint32_t OFFSET_PLAYER_Y   = 0x00253A8C;
constexpr uint32_t OFFSET_PLAYER_DIR = 0x00253A94;

// Overworld NPC Slot 1 (Renders your friend's character)
constexpr uint32_t OFFSET_NPC1_X     = 0x00253B48;
constexpr uint32_t OFFSET_NPC1_Y     = 0x00253B4C;
constexpr uint32_t OFFSET_NPC1_DIR   = 0x00253B54;

struct TrainerState {
    uint16_t mapId;
    uint16_t x;
    uint16_t y;
    uint8_t direction;
};

inline TrainerState ReadLocalTrainer(uint8_t* mainRAM) {
    TrainerState state{};
    if (!mainRAM) return state;
    state.mapId     = *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_MAP_ID);
    state.x         = *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_PLAYER_X);
    state.y         = *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_PLAYER_Y);
    state.direction = *(mainRAM + OFFSET_PLAYER_DIR);
    return state;
}

inline void WriteRemoteTrainer(uint8_t* mainRAM, TrainerState local, TrainerState remote) {
    if (!mainRAM) return;
    if (local.mapId == remote.mapId && remote.mapId != 0) {
        *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_NPC1_X) = remote.x;
        *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_NPC1_Y) = remote.y;
        *(mainRAM + OFFSET_NPC1_DIR) = remote.direction;
    } else {
        *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_NPC1_X) = 0xFFFF;
        *reinterpret_cast<uint16_t*>(mainRAM + OFFSET_NPC1_Y) = 0xFFFF;
    }
}
