/*
 * GameCube controller input for the 4dapter.
 * GameCube bus implementation derived from NicoHood/Nintendo (MIT License).
 */
#include "Gamecube_Controller.h"
#include "Gamecube_N64.h"

GamecubeController::GamecubeController(uint8_t dataPin)
  : pin(dataPin), status{0, 0, 0}, initialized(false), report{0}
{
}

bool GamecubeController::begin()
{
  digitalWrite(pin, LOW);
  pinMode(pin, INPUT);

  uint8_t initCommand[] = {0x00};
  if (gc_n64_send_get(pin, initCommand, sizeof(initCommand),
                      status, sizeof(status)) != sizeof(status)
      || status[0] != 0x09 || status[1] != 0x00)
  {
    initialized = false;
    return false;
  }

  uint8_t origin[10];
  uint8_t originCommand[] = {0x41};
  if (gc_n64_send_get(pin, originCommand, sizeof(originCommand),
                      origin, sizeof(origin)) != sizeof(origin))
  {
    initialized = false;
    return false;
  }

  initialized = true;
  return true;
}

bool GamecubeController::read()
{
  if (!initialized && !begin())
  {
    memset(report, 0, sizeof(report));
    return false;
  }

  uint8_t readCommand[] = {0x40, 0x03, 0x00};
  if (gc_n64_send_get(pin, readCommand, sizeof(readCommand),
                      report, sizeof(report)) != sizeof(report)
      || (report[0] & 0x20))
  {
    initialized = false;
    memset(report, 0, sizeof(report));
    return false;
  }

  return true;
}
