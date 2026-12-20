#define SDK_HEADER <probesdk/codec.h>
#include SDK_HEADER

#ifndef PUBLIC_SETTING
#error Missing public SDK definition
#endif

int answer();

#if PUBLIC_SETTING == 42
#define DETAIL_HEADER "private/detail.h"
#include DETAIL_HEADER
#endif
