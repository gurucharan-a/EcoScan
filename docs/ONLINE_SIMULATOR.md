# EcoScan online hardware simulation

EcoScan now has two complementary demos:

1. **Browser walkthrough:** open `/hardware-sim/` on the deployed EcoScan site. It visually demonstrates the scan → weigh → route → servo sequence. The sample classification and weight are simulated in the browser.
2. **Wokwi circuit simulation:** runs ESP32 firmware against virtual HX711 and servo components. It is useful for showing GPIO wiring, the serial monitor, sensor readings and servo movement.

## Open the browser walkthrough

After the Vercel deployment that includes these files is ready, open:

```text
https://<your-ecoscan-domain>/hardware-sim/
```

Choose an e-waste sample, adjust the simulated weight, and click **RUN CYCLE**. The emergency-stop and reset controls are included.

## Open the Wokwi circuit in the browser

1. Open [Wokwi's ESP32 project](https://wokwi.com/projects/new/esp32).
2. Replace the starter sketch with `simulation/wokwi/sketch.ino`.
3. Replace the starter diagram with `simulation/wokwi/diagram.json`.
4. Add the libraries listed in `simulation/wokwi/libraries.txt` (`ESP32Servo` and `HX711`) using Library Manager if Wokwi does not install them automatically.
5. Start the simulation. Adjust the virtual HX711 load-cell component to change its reading.
6. Open the Serial Monitor and send `R`, `P`, `C`, `H`, or `Q` to move the servo to Reuse, Repair, Recycle, Hazardous, or Quarantine. It returns to the 90° safe position after each movement.
7. Save the project in your Wokwi account to get a shareable Wokwi project URL.

## Wokwi pin mapping

| Component | Wokwi ESP32 pin |
|---|---|
| HX711 VCC | 3V3 |
| HX711 GND | GND |
| HX711 DT | GPIO 12 |
| HX711 SCK | GPIO 13 |
| Servo V+ | 5V |
| Servo GND | GND (common ground) |
| Servo PWM | GPIO 14 |

The Wokwi project uses an ESP32 DevKit board so the GPIOs are easy to inspect. The physical BOM may use an ESP32-CAM/OV2640 board; check the specific camera board's pin allocation before using these same pins on real hardware. Power a physical servo from a suitable separate 5V supply with a shared ground, not from the ESP32's 3.3V pin.

## Important demo boundary

- Browser walkthrough: scripted classification and simulated sensor readings; no hardware connection.
- Wokwi: virtual ESP32, HX711 and servo only; no real camera inference, cloud API or physical waste deposit.
- The current hardware has no bin-deposit sensor. A servo movement is not proof that an item landed in the intended bin.
