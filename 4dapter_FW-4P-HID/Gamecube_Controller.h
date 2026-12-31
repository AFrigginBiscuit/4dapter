/*
 * GameCube controller input for the 4dapter.
 * GameCube bus implementation derived from NicoHood/Nintendo (MIT License).
 */
#pragma once

#include <Arduino.h>

class GamecubeController
{
public:
  explicit GamecubeController(uint8_t pin);
  bool read();
  uint8_t report[8];

private:
  uint8_t pin;
  uint8_t status[3];
  bool initialized;
  bool begin();
};
