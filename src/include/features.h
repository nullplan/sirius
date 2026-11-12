#ifndef FEATURES_H
#define FEATURES_H

#define weak_alias(new, old) extern typeof(old) new __attribute__((weak, alias(#old)))
#define hidden __attribute__((visibility("hidden")))

#endif
