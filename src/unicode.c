// UTF-8 encoding and decoding for heredoc identifiers, written from the definition in RFC 3629.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Grammar Grove contributors

#include <stddef.h>
#include <stdint.h>

// Write the UTF-8 form of `codepoint` to `buffer`, which must hold at least 4 bytes, and return its length.
// Surrogates and values outside U+0000..U+10FFFF have no UTF-8 form: nothing is written and 0 is returned.
static size_t codepoint_to_utf8(int32_t codepoint, uint8_t *buffer) {
    if (codepoint < 0 || codepoint > 0x10FFFF || (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {
        return 0;
    }

    uint32_t bits = (uint32_t)codepoint;
    if (bits < 0x80) {
        buffer[0] = (uint8_t)bits;
        return 1;
    }

    size_t length = bits < 0x800 ? 2 : bits < 0x10000 ? 3 : 4;

    // Continuation bytes carry six bits each, filled from the last one backwards.
    for (size_t i = length - 1; i > 0; i--) {
        buffer[i] = (uint8_t)(0x80 | (bits & 0x3F));
        bits >>= 6;
    }

    // The lead byte starts with as many one bits as the sequence has bytes.
    buffer[0] = (uint8_t)((0xF00 >> length) | bits);
    return length;
}

// The number of bytes in the sequence that `lead` starts, or 0 if no sequence starts with it.
static size_t utf8_sequence_length(uint8_t lead) {
    if (lead < 0x80) {
        return 1;
    }
    if ((lead & 0xE0) == 0xC0) {
        return 2;
    }
    if ((lead & 0xF0) == 0xE0) {
        return 3;
    }
    if ((lead & 0xF8) == 0xF0) {
        return 4;
    }
    return 0;
}

// Decode `byte_count` bytes of `text` into `codepoints`, which must hold `byte_count` entries, and return how many
// were written. A byte that does not begin a complete sequence decodes to -1, which matches no input character.
static size_t utf8_to_codepoints(int32_t *codepoints, const uint8_t *text, size_t byte_count) {
    size_t count = 0;
    size_t start = 0;

    while (start < byte_count) {
        size_t length = utf8_sequence_length(text[start]);
        int32_t codepoint = -1;
        size_t consumed = 1;

        if (length > 0 && length <= byte_count - start) {
            uint32_t bits = length == 1 ? text[start] : text[start] & (0x7Fu >> length);
            size_t i = 1;
            while (i < length && (text[start + i] & 0xC0) == 0x80) {
                bits = (bits << 6) | (text[start + i] & 0x3F);
                i++;
            }
            if (i == length) {
                codepoint = (int32_t)bits;
                consumed = length;
            }
        }

        codepoints[count++] = codepoint;
        start += consumed;
    }

    return count;
}
