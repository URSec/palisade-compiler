/// Palisade feature configuration: the -fpalisade opt-in flag, which includes
/// pointer authentication unless -fno-pac-palisade is given.

/// The driver forwards the flag to cc1.
// RUN: %clang --target=armv8.1m.main-none-eabi -fpalisade -### -c %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=FLAG
// FLAG: "-fpalisade"
// FLAG-NOT: "-fno-pac-palisade"

/// -fno-pac-palisade is forwarded with -fpalisade, and is unused without it.
// RUN: %clang --target=armv8.1m.main-none-eabi -fpalisade -fno-pac-palisade -### -c %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOPAC
// NOPAC: "-fpalisade" "-fno-pac-palisade"
// RUN: %clang --target=armv8.1m.main-none-eabi -fno-pac-palisade -### -c %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=UNUSED
// UNUSED: argument unused during compilation: '-fno-pac-palisade'
// UNUSED-NOT: "-fpalisade"

/// The feature is off by default
// RUN: %clang --target=armv8.1m.main-none-eabi -### -c %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=OFF
// OFF-NOT: "-fpalisade"

/// C++ is accepted and only gets the hardening passes. The qualifier stays a
/// C only extension, so `__protected` is an ordinary identifier in C++.
// RUN: %clang --target=armv8.1m.main-none-eabi -fpalisade -x c++ -fsyntax-only -Xclang -verify %s
// RUN: not %clang --target=armv8.1m.main-none-eabi -fpalisade -x objective-c -fsyntax-only %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=OBJC
// OBJC: invalid argument '-fpalisade' not allowed with 'Objective-C'

/// Accepted targets. Armv8.1-M, either arm or thumb
/// For testing, X86 is also permitted
// RUN: %clang --target=armv8.1m.main-none-eabi -fpalisade -fsyntax-only %s
// RUN: %clang --target=thumbv8.1m.main-none-eabi -fpalisade -fsyntax-only %s
// RUN: %clang --target=x86_64-linux-gnu -fpalisade -fsyntax-only %s

/// Reject 64-bit Arm
// RUN: not %clang --target=aarch64-none-elf -fpalisade -fsyntax-only %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=AARCH64
// AARCH64: unsupported option '-fpalisade' for target 'aarch64-unknown-none-elf'

/// Reject riscv
// RUN: not %clang --target=riscv32-none-elf -fpalisade -fsyntax-only %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=TARGET
// TARGET: unsupported option '-fpalisade' for target 'riscv32-unknown-none-elf'

/// Reject LTO
// RUN: not %clang --target=armv8.1m.main-none-eabi -fpalisade -flto -c %s -o /dev/null 2>&1 \
// RUN:   | FileCheck %s --check-prefix=LTO
// LTO: invalid argument '-fpalisade' not allowed with '-flto=full'

/// Enabling the feature alone changes no existing behaviour.
// RUN: %clang --target=armv8.1m.main-none-eabi -fpalisade -fsyntax-only -Xclang -verify %s
// expected-no-diagnostics
int ordinary(void) { return 0; }
#ifdef __cplusplus
int __protected;
#endif
