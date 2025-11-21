uint64_t mirror_x(uint64_t v) {
    // Step 1: swap bit0 <-> bit3 in every nibble
    v = ((v & 0x1111111111111111ULL) << 3)  // bit0 → bit3
      | ((v & 0x8888888888888888ULL) >> 3)  // bit3 → bit0
      | (v & 0x6666666666666666ULL);        // keep bit1 and bit2

    // Step 2: swap bit1 <-> bit2 in every nibble
    v = ((v & 0x2222222222222222ULL) << 1)  // bit1 → bit2
      | ((v & 0x4444444444444444ULL) >> 1)  // bit2 → bit1
      | (v & 0x9999999999999999ULL);        // keep bit0 and bit3

    return v;
}

uint64_t mirror_y(uint64_t v) {
    // Swap row0 <-> row3: groups of 4 bits
    v = ((v & 0x000F000F000F000FULL) << 12) // row0 → row3
      | ((v & 0xF000F000F000F000ULL) >> 12) // row3 → row0
      |  (v & 0x0FF00FF00FF00FF0ULL);       // keep row1 & row2

    // Swap row1 <-> row2
    v = ((v & 0x00F000F000F000F0ULL) << 4)  // row1 → row2
      | ((v & 0x0F000F000F000F00ULL) >> 4)  // row2 → row1
      |  (v & 0xF00FF00FF00FF00FULL);       // keep row0 & row3

    return v;
}

uint64_t mirror_z(uint64_t v) {
    // swap 16-bit blocks: (0 <-> 3) and (1 <-> 2)
    v = ((v & 0x000000000000FFFFULL) << 48)     // layer0 → layer3
      | ((v & 0x00000000FFFF0000ULL) << 16)     // layer1 → layer2
      | ((v & 0x0000FFFF00000000ULL) >> 16)     // layer2 → layer1
      | ((v & 0xFFFF000000000000ULL) >> 48);    // layer3 → layer0
    return v;
}

uint64_t mirror_xy(uint64_t v) {
    return mirror_x(mirror_y(v));
}

uint64_t mirror_xz(uint64_t v) {
    return mirror_x(mirror_z(v));
}

uint64_t mirror_yz(uint64_t v) {
    return mirror_y(mirror_z(v));
}

uint64_t mirror_xyz(uint64_t v) {
    return mirror_x(mirror_y(mirror_z(v)));
}