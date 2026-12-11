#ifndef BASE64_CODEC_H
#define BASE64_CODEC_H

#include <stddef.h>

size_t base64_encoded_size(size_t length);
size_t base64_decoded_size(const char *source, size_t length);
int base64_encode(const unsigned char *source, size_t length, char *target, size_t target_size);
int base64_decode(const char *source, size_t length, unsigned char *target, size_t target_size);

#endif
