#pragma once
namespace features {
	//DBG
	inline bool enableDebugLogs = true;

	//QS
	inline bool fastShoot = false;
	inline bool fastScope = false;
	inline bool fastRecoil = false;
	inline bool quickSwap = false;

	//FOV
	inline bool nozoom = false;
	inline float mainFOV = 110.0f;
	inline float sprintFOV = 110.0f;
	inline float aimFOV = 110.0f;

	//MISC
	inline bool noSpread = false;
	inline bool freeCam = false;
	inline bool crosshair = false;
}