#ifndef ANTIBOB_ANTIBOB_INTERFACE_H
#define ANTIBOB_ANTIBOB_INTERFACE_H

#include <polybob/base/dynamic.h>

#include <cstddef>

#ifndef ANTIBOTAPI
#define ANTIBOTAPI DYNAMIC_IMPORT
#endif

extern "C" {
ANTIBOTAPI int AntibobModuleAbiVersion();
ANTIBOTAPI bool AntibobOnUdpRecv(int ClientId, bool IsSixup, const unsigned char *pData, size_t DataSize);
}

#endif
