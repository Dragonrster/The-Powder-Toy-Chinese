#pragma once
#include "Config.h"
#include "SimulationConfig.h"
#include "common/String.h"
#include "common/Localization.h"
#include <cstring>

inline ByteString VersionInfo()
{
	ByteStringBuilder sb;
	sb << DISPLAY_VERSION[0] << "." << DISPLAY_VERSION[1];
	if constexpr (!SNAPSHOT)
	{
		sb << "." << APP_VERSION.build;
	}
	sb << " " << IDENT;
	if constexpr (MOD)
	{
		sb << " MOD " << MOD_ID << " UPSTREAM " << UPSTREAM_VERSION.build;
	}
	if constexpr (SNAPSHOT)
	{
		sb << " SNAPSHOT " << APP_VERSION.build;
	}
	if constexpr (LUACONSOLE)
	{
		sb << " LUACONSOLE";
	}
	if constexpr (NOHTTP)
	{
		sb << " NOHTTP";
	}
	else if constexpr (ENFORCE_HTTPS)
	{
		sb << " HTTPS";
	}
	if constexpr (DEBUG)
	{
		sb << " DEBUG";
	}
	return sb.Build();
}

inline ByteString IntroText()
{
	auto tr = [](const char *key) { return Localization::Ref().Tr(key).ToUtf8(); };
	ByteStringBuilder sb;
	sb << tr("intro.title_prefix") << APPNAME << tr("intro.title_after_name") << DISPLAY_VERSION[0] << "." << DISPLAY_VERSION[1] << tr("intro.title_after_version")
	      << tr("intro.f1_hint")
	      << "\n"
	      << tr("intro.material.hover")
	      << tr("intro.material.pick")
	      << tr("intro.draw.freeform")
	      << "\n"
	      << tr("intro.tool.size")
	      << tr("intro.tool.sample")
	      << tr("intro.control.copy_paste_cut")
	      << tr("intro.paste.rotate")
	      << tr("intro.draw.straight")
	      << tr("intro.draw.rectangles")
	      << tr("intro.draw.flood_fill")
	      << "\n"
	      << tr("intro.sim.pause")
	      << tr("intro.tool.undo")
	      << tr("intro.save.stamps")
	      << "\n"
	      << tr("intro.view_modes")
	      << tr("intro.hud.debug")
	      << tr("intro.zoom.tool")
	      << tr("intro.highlight")
	      << "\n";
	if constexpr (BETA)
	{
		sb << tr("intro.beta.warning")
		   << tr("intro.beta.publish");
	}
	else
	{
		sb << tr("intro.online.register") << "\br" << SERVER << "/Register.html\n";
	}
	if constexpr (std::string_view(IDENT_PLATFORM) == "EMSCRIPTEN")
	{
		sb << tr("intro.web.local_saves_warning");
	}
	sb << tr("intro.version_prefix") << VersionInfo();
	return sb.Build();
}