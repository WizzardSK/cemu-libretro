/* Switch 2 (libounce): no prctl; naming a mapping is best effort anyway */
#pragma once
static inline int prctl(int option, ...) { (void)option; return -1; }
