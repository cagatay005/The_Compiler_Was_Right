// legacy_banner.h -- the C library from the lab kit. Not mine, can't change it.
#pragma once
#ifdef __cplusplus
extern "C" {
#endif

/* Upper-cases the banner and turns '_' into '-', in place. */
void normalize_banner(char* buf);

/* Adds up the bytes. Only reads -- it just never learned about const. */
unsigned banner_checksum(char* buf);

#ifdef __cplusplus
}
#endif
