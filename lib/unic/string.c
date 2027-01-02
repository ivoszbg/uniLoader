/* SPDX-License-Identifier: MIT */
/*
 * Copyright (c) 2024, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 */

#include "stdbool.h"
#include "string.h"

void *memcpy(void *dst, const void *src, size_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    uintptr_t diff = (uintptr_t)d ^ (uintptr_t)s;

    if ((diff & 1) == 0) {
        if (n >= 1 && ((uintptr_t)d & 1)) {
            *d++ = *s++;
            n -= 1;
        }
        if ((diff & 2) == 0) {
            if (n >= 2 && ((uintptr_t)d & 2)) {
                *(uint16_t *)d = *(const uint16_t *)s;
                d += 2;
                s += 2;
                n -= 2;
            }
#ifdef __aarch64__
            if ((diff & 4) == 0) {
                if (n >= 4 && ((uintptr_t)d & 4)) {
                    *(uint32_t *)d = *(const uint32_t *)s;
                    d += 4;
                    s += 4;
                    n -= 4;
                }

                uint64_t *wd = (uint64_t *)d;
                const uint64_t *ws = (const uint64_t *)s;
                while (n >= 32) {
                    *wd++ = *ws++;
                    *wd++ = *ws++;
                    *wd++ = *ws++;
                    *wd++ = *ws++;
                    n -= 32;
                }
                while (n >= 8) {
                    *wd++ = *ws++;
                    n -= 8;
                }
                d = (uint8_t *)wd;
                s = (const uint8_t *)ws;
            }
            if (n >= 4 && (((uintptr_t)d | (uintptr_t)s) & 3) == 0) {
                *(uint32_t *)d = *(const uint32_t *)s;
                d += 4;
                s += 4;
                n -= 4;
            }
#elif defined(__arm__)
            uint32_t *wd = (uint32_t *)d;
            const uint32_t *ws = (const uint32_t *)s;
            while (n >= 16) {
                *wd++ = *ws++;
                *wd++ = *ws++;
                *wd++ = *ws++;
                *wd++ = *ws++;
                n -= 16;
            }
            while (n >= 4) {
                *wd++ = *ws++;
                n -= 4;
            }
            d = (uint8_t *)wd;
            s = (const uint8_t *)ws;
#endif
        }
        if (n >= 2 && (((uintptr_t)d | (uintptr_t)s) & 1) == 0) {
            *(uint16_t *)d = *(const uint16_t *)s;
            d += 2;
            s += 2;
            n -= 2;
        }
    }

    while (n--) {
        *d++ = *s++;
    }

    return dst;
}

void *memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    if (d == s || n == 0) {
        return dst;
    }

    if (d < s || d >= s + n) {
        return memcpy(dst, src, n);
    }

    d += n;
    s += n;
    uintptr_t diff = (uintptr_t)d ^ (uintptr_t)s;

    if ((diff & 1) == 0) {
        if (n >= 1 && ((uintptr_t)d & 1)) {
            *--d = *--s;
            n -= 1;
        }
        if ((diff & 2) == 0) {
            if (n >= 2 && ((uintptr_t)d & 2)) {
                d -= 2;
                s -= 2;
                *(uint16_t *)d = *(const uint16_t *)s;
                n -= 2;
            }
#ifdef __aarch64__
            if ((diff & 4) == 0) {
                if (n >= 4 && ((uintptr_t)d & 4)) {
                    d -= 4;
                    s -= 4;
                    *(uint32_t *)d = *(const uint32_t *)s;
                    n -= 4;
                }

                uint64_t *wd = (uint64_t *)d;
                const uint64_t *ws = (const uint64_t *)s;
                while (n >= 32) {
                    *--wd = *--ws;
                    *--wd = *--ws;
                    *--wd = *--ws;
                    *--wd = *--ws;
                    n -= 32;
                }
                while (n >= 8) {
                    *--wd = *--ws;
                    n -= 8;
                }
                d = (uint8_t *)wd;
                s = (const uint8_t *)ws;
            }
            if (n >= 4 && (((uintptr_t)d | (uintptr_t)s) & 3) == 0) {
                d -= 4;
                s -= 4;
                *(uint32_t *)d = *(const uint32_t *)s;
                n -= 4;
            }
#elif defined(__arm__)
            uint32_t *wd = (uint32_t *)d;
            const uint32_t *ws = (const uint32_t *)s;
            while (n >= 16) {
                *--wd = *--ws;
                *--wd = *--ws;
                *--wd = *--ws;
                *--wd = *--ws;
                n -= 16;
            }
            while (n >= 4) {
                *--wd = *--ws;
                n -= 4;
            }
            d = (uint8_t *)wd;
            s = (const uint8_t *)ws;
#endif
        }
        if (n >= 2 && (((uintptr_t)d | (uintptr_t)s) & 1) == 0) {
            d -= 2;
            s -= 2;
            *(uint16_t *)d = *(const uint16_t *)s;
            n -= 2;
        }
    }

    while (n--) {
        *--d = *--s;
    }

    return dst;
}

void *memset (void *m, int c, size_t n)
{
	char *s = (char *) m;

	unsigned int i;
	unsigned long buffer;
	unsigned long *aligned_addr;
	unsigned int d = c & 0xff;

	while (UNALIGNED (s)) {
		if (n--)
			*s++ = (char) c;
		else
			return m;
	}

	if (!TOO_SMALL (n)) {
		/* If we get this far, we know that n is large and s is word-aligned. */
		aligned_addr = (unsigned long *) s;

		/*
		 * Store D into each char sized location in BUFFER so that
		 * we can set large blocks quickly.
		 */
		buffer = (d << 8) | d;
		buffer |= (buffer << 16);
		for (i = 32; i < LBLOCKSIZE * 8; i <<= 1)
			buffer = (buffer << i) | buffer;

		/* Unroll the loop. */
		while (n >= LBLOCKSIZE*4) {
			*aligned_addr++ = buffer;
			*aligned_addr++ = buffer;
			*aligned_addr++ = buffer;
			*aligned_addr++ = buffer;
			n -= 4*LBLOCKSIZE;
		}

		while (n >= LBLOCKSIZE)	{
			*aligned_addr++ = buffer;
			n -= LBLOCKSIZE;
		}

		/* Pick up the remainder with a bytewise loop.	*/
		s = (char*)aligned_addr;
	}

	return m;
}

int memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char *p1 = (const unsigned char *)s1;
	const unsigned char *p2 = (const unsigned char *)s2;

	while (n--) {
		if (*p1 != *p2) {
			return *p1 - *p2;
		}

		++p1;
		++p2;
	}

	return 0;
}

void *memchr(const void *s, int c, size_t n)
{
	const unsigned char *p = (const unsigned char *)s;

	while (n--) {
		if (*p == (unsigned char)c) {
			return (void *)p;
		}

		++p;
	}

	return NULL;
}

char *strcpy(char *s1, const char *s2)
{
	char *rc = s1;

	while ((*s1++ = *s2++)) {
		/* EMPTY */
	}

	return rc;
}


char *strncpy(char *d, char *s, long n)
{
	int len = strlen(s);
	if (len > n)
		len = n;
	memcpy(d, s, len);
	memset(d + len, 0, n - len);
	return d;
}

char *strcat(char *d, char *s)
{
	strcpy(d + strlen(d), s);
	return d;
}

int strcmp(const char *s1, const char *s2)
{
	while ((*s1) && (*s1 == *s2)) {
		++s1;
		++s2;
	}

	return (*(unsigned char *)s1 - *(unsigned char *)s2);
}

int strncmp(const char *s1, const char *s2, size_t n)
{
	while (n && *s1 && (*s1 == *s2)) {
		++s1;
		++s2;
		--n;
	}

	if (n == 0) {
		return 0;
	} else {
		return (*(unsigned char *)s1 - *(unsigned char *)s2);
	}
}

size_t strlen(const char *s)
{
	size_t rc = 0;

	while (s[rc]) {
		++rc;
	}

	return rc;
}

size_t strnlen(const char *s, size_t n)
{
	size_t rc = 0;

	while (rc < n && s[rc]) {
		++rc;
	}

	return rc;
}

char *strchr(const char *s, int c)
{
	do {
		if (*s == (char)c) {
			return (char *)s;
		}
	} while (*s++);

	return NULL;
}

char *strrchr(const char *s, int c)
{
	size_t i = 0;

	while (s[i++]) {
		/* EMPTY */
	}

	do {
		if (s[--i] == (char)c) {
			return (char *)s + i;
		}
	} while (i);

	return NULL;
}

/* Very naive, no attempt to check for errors */
long atol(const char *s)
{
	long val = 0;
	bool neg = false;

	if (*s == '-') {
		neg = true;
		s++;
	}

	while (*s >= '0' && *s <= '9')
		val = (val * 10) + (*s++ - '0');

	if (neg)
		val = -val;

	return val;
}

void writel(unsigned int value, void* address)
{
	volatile unsigned int* ptr = (volatile unsigned int*)address;
	*ptr = value;
}

uint32_t readl(volatile uint32_t *addr)
{
	return *addr;
}
