// Defines a seed generator at compile time
#define ARDUINO_COMPILE_SEED ((uint32_t)(\
  ((__TIME__[7] - '0') * 1ULL)       + \
  ((__TIME__[6] - '0') * 10ULL)      + \
  ((__TIME__[4] - '0') * 60ULL)      + \
  ((__TIME__[3] - '0') * 600ULL)     + \
  ((__TIME__[1] - '0') * 3600ULL)    + \
  ((__TIME__[0] - '0') * 36000ULL)   + \
  ((__DATE__[5] - '0') * 86400ULL)   + \
  ((__DATE__[4] - '0') * 864000ULL)    \
))

