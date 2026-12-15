#pragma once
#include "Cafe/OS/RPL/COSModule.h"

namespace nn::nfp
{
	uint32 NFCGetTagInfo(uint32 index, uint32 timeout, MPTR functionPtr, void* userParam);

	COSModule* GetModule();
}

void nnNfp_load();
void nnNfp_update();

bool nnNfp_isInitialized();
// How long a tag touched from a file stays on the reader; 1500 ms by default.
void nnNfp_setTouchDuration(uint32 milliseconds);
// Whether an amiibo that was never given an owner is reported with the
// current account's Mii as owner (true) or with an empty owner (false, as
// standalone Cemu does).
void nnNfp_setOwnerFallback(bool enabled);
// Takes the touched amiibo off the reader now, as lifting a figure would:
// the title's deactivate event is signalled. False when none was on it.
bool nnNfp_removeAmiibo();
bool nnNfp_touchNfcTagFromFile(const fs::path& filePath, uint32* nfcError);

#define NFP_STATE_NONE			(0)
#define NFP_STATE_INIT			(1)
#define NFP_STATE_RW_SEARCH		(2)
#define NFP_STATE_RW_ACTIVE		(3)
#define NFP_STATE_RW_DEACTIVE	(4)
#define NFP_STATE_RW_MOUNT		(5)
#define NFP_STATE_UNEXPECTED	(6)
#define NFP_STATE_RW_MOUNT_ROM	(7)
