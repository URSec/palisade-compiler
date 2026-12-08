//===- palisade_mem.h - Cross-domain memory primitives -------------------===//
//
//     Bounded copies between the protected and ordinary domains.
//     Copyright (c) 2026, Pengxiang Huang, University of Rochester
//
// Part of the palisade project, under the Apache License v2.0 with LLVM
// Exceptions.
// See LICENSE.txt in the top-level directory for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef PALISADE_PALISADE_MEM_H
#define PALISADE_PALISADE_MEM_H

#include <stddef.h>
#include <stdint.h>

static inline int palisade_memcpy_to_protected(__protected void *dst,
                                               size_t dst_max_len,
                                               const void *src, size_t len) {
  if (len > dst_max_len) {
    __builtin_trap();
  }
  __protected uint8_t *d = (__protected uint8_t *)dst;
  const uint8_t *s = (const uint8_t *)src;
  for (size_t i = 0; i < len; i++) {
    d[i] = s[i];
  }
  return 0;
}

static inline int palisade_memcpy_from_protected(void *dst, size_t dst_max_len,
                                                 const __protected void *src,
                                                 size_t len) {
  if (len > dst_max_len) {
    __builtin_trap();
  }
  uint8_t *d = (uint8_t *)dst;
  const __protected uint8_t *s = (const __protected uint8_t *)src;
  for (size_t i = 0; i < len; i++) {
    d[i] = s[i];
  }
  return 0;
}

static inline void palisade_memset_protected(__protected void *dst, int val,
                                             size_t len) {
  __protected uint8_t *d = (__protected uint8_t *)dst;
  uint8_t b = (uint8_t)val;
  for (size_t i = 0; i < len; i++) {
    d[i] = b;
  }
}

static inline void
palisade_memset_explicit_protected(volatile __protected void *dst, int val,
                                   size_t len) {
  volatile __protected uint8_t *d = (volatile __protected uint8_t *)dst;
  uint8_t b = (uint8_t)val;
  for (size_t i = 0; i < len; i++) {
    d[i] = b;
  }
}

#endif // PALISADE_PALISADE_MEM_H
