/*
Stable Stream Source for OBS Studio
Copyright (C) 2026 Glowfish GmbH & Co. KG

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#include <obs-module.h>
#include <plugin-support.h>

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE(PLUGIN_NAME, "en-US")

extern struct obs_source_info stable_stream_source_info;

bool obs_module_load(void)
{
	/* This build is made for one OBS Studio major version (FFmpeg libraries
	 * and libobs of that version). Refuse to load into an older OBS, which
	 * does not check this itself before OBS 32. */
	uint32_t obs_ver = obs_get_version();
	if ((obs_ver >> 24) < LIBOBS_API_MAJOR_VER) {
		obs_log(LOG_ERROR,
			"plugin version %s is built for OBS Studio %d.%d, this is OBS Studio %s. "
			"Not loaded, please install the plugin version made for OBS Studio %u.x",
			PLUGIN_VERSION, LIBOBS_API_MAJOR_VER, LIBOBS_API_MINOR_VER, obs_get_version_string(),
			obs_ver >> 24);
		return false;
	}

	obs_register_source(&stable_stream_source_info);
	obs_log(LOG_INFO, "plugin loaded successfully (version %s, built %s for OBS Studio %d.%d, running on %s)",
		PLUGIN_VERSION, PLUGIN_BUILD_DATE, LIBOBS_API_MAJOR_VER, LIBOBS_API_MINOR_VER,
		obs_get_version_string());
	return true;
}

void obs_module_unload(void)
{
	obs_log(LOG_INFO, "plugin unloaded");
}
