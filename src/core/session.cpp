#include "core/session.h"

#include "settings.h"

namespace session {

void prepareForAppTermination() {
    settings::saveSettings();
}

} // namespace session