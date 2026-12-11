#include "base64_codec.h"

static const char ALPHABET[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static int value_of(char character) {
    for (int index = 0; index < 64; index += 1) {
        if (ALPHABET[index] == character) {
            return index;
        }
    }
    return -1;
}

size_t base64_encoded_size(size_t length) {
    return (length + 2) / 3 * 4 + 1;
}

size_t base64_decoded_size(const char *source, size_t length) {
    if (length % 4 != 0) {
        return (size_t)-1;
    }
    if (source == NULL) {
        return length == 0 ? 0 : (size_t)-1;
    }
    size_t padding = 0;
    if (length > 0 && source[length - 1] == '=') {
        padding += 1;
    }
    if (length > 1 && source[length - 2] == '=') {
        padding += 1;
    }
    return length / 4 * 3 - padding;
}

int base64_encode(const unsigned char *source, size_t length, char *target, size_t target_size) {
    if (target == NULL || (source == NULL && length != 0)) {
        return -1;
    }
    if (target_size < base64_encoded_size(length)) {
        return -1;
    }
    size_t out = 0;
    size_t index = 0;
    while (index < length) {
        size_t remaining = length - index;
        unsigned int first = source[index];
        unsigned int second = remaining > 1 ? source[index + 1] : 0u;
        unsigned int third = remaining > 2 ? source[index + 2] : 0u;
        target[out] = ALPHABET[first >> 2];
        out += 1;
        target[out] = ALPHABET[((first & 0x03u) << 4) | (second >> 4)];
        out += 1;
        target[out] = remaining > 1 ? ALPHABET[((second & 0x0Fu) << 2) | (third >> 6)] : '=';
        out += 1;
        target[out] = remaining > 2 ? ALPHABET[third & 0x3Fu] : '=';
        out += 1;
        index += remaining > 3 ? 3 : remaining;
    }
    target[out] = '\0';
    return (int)out;
}

int base64_decode(const char *source, size_t length, unsigned char *target, size_t target_size) {
    if (source == NULL || target == NULL) {
        return -1;
    }
    size_t expected = base64_decoded_size(source, length);
    if (expected == (size_t)-1 || target_size < expected) {
        return -1;
    }
    size_t out = 0;
    for (size_t index = 0; index < length; index += 4) {
        int first = value_of(source[index]);
        int second = value_of(source[index + 1]);
        int third = source[index + 2] == '=' ? -2 : value_of(source[index + 2]);
        int fourth = source[index + 3] == '=' ? -2 : value_of(source[index + 3]);
        if (first < 0 || second < 0 || third == -1 || fourth == -1) {
            return -1;
        }
        if (out >= target_size) {
            return -1;
        }
        target[out] = (unsigned char)((first << 2) | (second >> 4));
        out += 1;
        if (third >= 0) {
            if (out >= target_size) {
                return -1;
            }
            target[out] = (unsigned char)(((second & 0x0F) << 4) | (third >> 2));
            out += 1;
            if (fourth >= 0) {
                if (out >= target_size) {
                    return -1;
                }
                target[out] = (unsigned char)(((third & 0x03) << 6) | fourth);
                out += 1;
            }
        }
    }
    return (int)out;
}
