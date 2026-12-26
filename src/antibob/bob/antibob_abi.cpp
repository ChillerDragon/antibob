#include "antibob_abi.h"

#include <dlfcn.h>
#include <polybob/base/log.h>
#include <polybob/base/system.h>

#define LOOKUP_SYM(name) \
	m_pfn##name = (F##name)dlsym(RTLD_DEFAULT, "Antibob" #name); \
	if(!m_pfn##name) \
		log_error("antibot", "symbol 'Antibob" #name "' not found");

void CAntibobAbi::OnInit()
{
	LOOKUP_SYM(ServerAbiVersion);

	if(ServerAbiVersion() != OwnAbiVersion())
	{
		log_error("antibot/antibob", "antibob abi version mismatch server=%d antibob=%d", ServerAbiVersion(), OwnAbiVersion());
		return;
	}

	LOOKUP_SYM(Rcon);
}

#undef LOOKUP_SYM

int CAntibobAbi::ServerAbiVersion()
{
	if(!m_pfnServerAbiVersion)
		return 0;
	return m_pfnServerAbiVersion();
}

bool CAntibobAbi::Rcon(const char *pLine)
{
	if(!m_pfnRcon)
		return false;
	m_pfnRcon(pLine);
	return true;
}
