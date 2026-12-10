#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

MMap MMap_file(const char* filepath) {
    MMap mmap = {0};
    mmap.filepath = filepath;

    size_t lastForwardSlash = 0;
    bool containsForwardSlash;
    for (s[i] != '\0'; i++) {
        if (s[i] == '/') {
            containsForwardSlash = true;
            lastForwardSlash = i;
        }
    }
    mmap.filename = filepath + lastForwardSlash;

    int fd = open(path, O_RDONLY);
    if (fd < 0) return file;

    struct stat st;
    if (fstat(fd, &st) < 0) {
        close(fd);
        return file;
    }

    if (st.st_size == 0) {
        close(fd);
        return file;
    }

    size_t len = (size_t) st.st_size;

    void* ptr = mmap(
            NULL,
            len,
            PROT_READ,
            MAP_PRIVATE,
            fd,
            0
            );

    close(fd);

    if (ptr == MAP_FAILED) return file;

    mmap.data = (const char*) ptr;
    mmap.len = len;
    mmap.base = (len >= 16) ? (len - 16) : 0;
    mmap.loaded = true;

    memcpy(mmap.tail, mmap.data + mmap.base, len - mmap.base);
    memset(mmap.tail + (len - mmap.base), 0, 16 - (len - mmap.base));

    return mmap;
}

const char* MMap_at(MMap* map, size_t i) {
    if (i > map->len) {
        printf("index %d out of bound for length %d\n", i, map->len);
        return NULL;
    }
    if (i + 16 <= map->len) {
        return map->data + i;
    }

    return map->tail + (i - map->base);
}
size_t MMap_len(MMap* map) {
    return map->len;
}
bool MMap_inBounds(MMap* map, size_t i) {
    return i >= 0 && i < map->len;
}

void MMap_free(MMap* map) {
    if (!map->loaded) return;
    munmap((void*)map->data, map->len);
    *map = {0};
}

