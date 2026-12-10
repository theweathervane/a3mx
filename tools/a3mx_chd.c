/* a3mx-chd: a disc image's data, for the Python tools (tools/disc_image.py), whether it is a .chd or an .iso
 * (src/platform/disc_image.h; libchdr, third_party/libchdr). Python's own library has no zstd before 3.14
 * and no FLAC, the codecs chdman uses, so the tools read a CHD through this program instead.
 *
 *   a3mx-chd info IMAGE            one line of JSON: kind, size, the CHD's recorded SHA-1 and its codecs
 *   a3mx-chd serve IMAGE           the info line, then answers reads: "OFFSET LENGTH\n" on stdin gives an
 *                                  8-byte little-endian length and that many bytes on stdout (a length of
 *                                  -1 is followed by one line saying why); end of input ends it
 *   a3mx-chd extract IMAGE OUT     the data as a plain ISO into OUT (- for stdout)
 *
 * Exit status 0, or 1 with the reason on stderr. Built with every preset (CMakeLists.txt), and on its own
 * (preset chd: build-chd/) by tools/disc_image.py when a CHD is read before any build has made it. */
#include "disc_image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static int usage(void) {
    fprintf(stderr, "usage: a3mx-chd info IMAGE | serve IMAGE | extract IMAGE OUT\n");
    return 1;
}

static void json_string(FILE *o, const char *s) {
    fputc('"', o);
    for (; *s; s++) {
        if (*s == '"' || *s == '\\') fputc('\\', o);
        if ((unsigned char)*s < 32) fprintf(o, "\\u%04x", *s);
        else fputc(*s, o);
    }
    fputc('"', o);
}

static void info(FILE *o, DiscImage *d) {
    fprintf(o, "{\"kind\": ");
    json_string(o, disc_image_kind(d));
    fprintf(o, ", \"size\": %llu, \"chd\": %s, \"sha1\": ", (unsigned long long)disc_image_size(d), disc_image_is_chd(d) ? "true" : "false");
    json_string(o, disc_image_chd_sha1(d));
    fprintf(o, ", \"codecs\": ");
    json_string(o, disc_image_chd_codecs(d));
    fprintf(o, "}\n");
}

static void put_len(long long n) {
    unsigned char b[8];
    for (int i = 0; i < 8; i++) b[i] = (unsigned char)((unsigned long long)n >> (8 * i));
    fwrite(b, 1, 8, stdout);
}

static int serve(DiscImage *d) {
    info(stdout, d);
    fflush(stdout);
    char line[128];
    unsigned char *buf = NULL;
    size_t cap = 0;
    while (fgets(line, sizeof line, stdin)) {
        unsigned long long at = 0, n = 0;
        if (sscanf(line, "%llu %llu", &at, &n) != 2) continue;
        if (n > (64u << 20)) { put_len(-1); printf("a read of more than 64 MB at once\n"); fflush(stdout); continue; }
        if (n > cap) { free(buf); cap = (size_t)n; buf = (unsigned char *)malloc(cap ? cap : 1); }
        if (!buf) return 1;
        if (disc_image_read(d, at, buf, (size_t)n)) { put_len(-1); printf("%s\n", disc_image_error(d)); fflush(stdout); continue; }
        put_len((long long)n);
        fwrite(buf, 1, (size_t)n, stdout);
        fflush(stdout);
    }
    free(buf);
    return 0;
}

static int extract(DiscImage *d, const char *out) {
    FILE *o = strcmp(out, "-") ? fopen(out, "wb") : stdout;
    if (!o) { fprintf(stderr, "a3mx-chd: cannot write %s\n", out); return 1; }
    enum { CHUNK = 1 << 20 };
    unsigned char *buf = (unsigned char *)malloc(CHUNK);
    uint64_t size = disc_image_size(d), at = 0;
    int rc = 0;
    while (at < size) {
        size_t n = size - at < CHUNK ? (size_t)(size - at) : CHUNK;
        if (disc_image_read(d, at, buf, n)) { fprintf(stderr, "a3mx-chd: %s\n", disc_image_error(d)); rc = 1; break; }
        if (fwrite(buf, 1, n, o) != n) { fprintf(stderr, "a3mx-chd: cannot write %s\n", out); rc = 1; break; }
        at += n;
    }
    free(buf);
    if (o != stdout && fclose(o)) rc = 1;
    return rc;
}

int main(int argc, char **argv) {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stdin), _O_BINARY);
#endif
    if (argc < 3) return usage();
    char err[512];
    DiscImage *d = disc_image_open(argv[2], err, sizeof err);
    if (!d) { fprintf(stderr, "a3mx-chd: %s: %s\n", argv[2], err); return 1; }
    int rc;
    if (!strcmp(argv[1], "info")) { info(stdout, d); rc = 0; }
    else if (!strcmp(argv[1], "serve")) rc = serve(d);
    else if (!strcmp(argv[1], "extract") && argc >= 4) rc = extract(d, argv[3]);
    else rc = usage();
    disc_image_close(d);
    return rc;
}
