#pragma once

#include <httplib.h>

#include "latest_reading.h"

void setup_routes(httplib::Server& server, const LatestReading& latest);
