#include "base64_codec.h"

#include <assert.h>
#include <string.h>

static void check_encode(const char *plain, const char *expected) {
    char encoded[64];
    size_t length = strlen(plain);
    int written = base64_encode((const unsigned char *)plain, length, encoded, sizeof(encoded));
    assert(written == (int)strlen(expected));
    assert(strcmp(encoded, expected) == 0);
}

static void check_decode(const char *encoded, const char *expected) {
    unsigned char decoded[64];
    size_t length = strlen(encoded);
    int written = base64_decode(encoded, length, decoded, sizeof(decoded));
    assert(written == (int)strlen(expected));
    assert(memcmp(decoded, expected, (size_t)written) == 0);
}

int main(void) {
    /* RFC 4648 test vectors */
    check_encode("", "");
    check_encode("f", "Zg==");
    check_encode("fo", "Zm8=");
    check_encode("foo", "Zm9v");
    check_encode("foob", "Zm9vYg==");
    check_encode("fooba", "Zm9vYmE=");
    check_encode("foobar", "Zm9vYmFy");

    check_decode("", "");
    check_decode("Zg==", "f");
    check_decode("Zm8=", "fo");
    check_decode("Zm9v", "foo");
    check_decode("Zm9vYmFy", "foobar");

    assert(base64_encoded_size(0) == (size_t)1);
    assert(base64_encoded_size(3) == (size_t)5);
    assert(base64_decoded_size("Zm9vYmFy", (size_t)8) == (size_t)6);
    assert(base64_decoded_size("Zg==", (size_t)4) == (size_t)1);
    assert(base64_decoded_size("Zg=", (size_t)3) == (size_t)-1);

    /* binary round trip of the full byte range */
    unsigned char source[256];
    for (unsigned int index = 0; index < 256; index += 1) {
        source[index] = (unsigned char)index;
    }
    char encoded[512];
    unsigned char decoded[256];
    int encoded_length = base64_encode(source, sizeof(source), encoded, sizeof(encoded));
    assert(encoded_length > 0);
    int decoded_length = base64_decode(encoded, (size_t)encoded_length, decoded, sizeof(decoded));
    assert(decoded_length == 256);
    assert(memcmp(source, decoded, sizeof(source)) == 0);

    /* error handling */
    char small[2];
    assert(base64_encode((const unsigned char *)"abc", 3, small, sizeof(small)) == -1);
    assert(base64_decode("Zm9v", 4, decoded, 2) == -1);
    assert(base64_decode("Z!9v", 4, decoded, sizeof(decoded)) == -1);
    assert(base64_encode(NULL, 1, encoded, sizeof(encoded)) == -1);
    return 0;
}
