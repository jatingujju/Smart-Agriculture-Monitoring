# Smart Agriculture Monitoring

A greenhouse simulation that decides when to water, ventilate and switch on a grow light. The dashboard samples simulated soil moisture, temperature, humidity and light every five seconds.

![Dry soil with irrigation blocked by the simulated rain forecast](docs/rain.webp)

## Try the irrigation rule

1. Start Docker Desktop. From the project folder on Windows, run `Start-MQTT.bat`.
2. Open the [local dashboard](http://127.0.0.1:1880/farm). Keep the pump in **Auto**.
3. Select **Dry soil** and wait for the next reading. The pump turns on.
4. Choose **Rain expected**. The soil is still dry, but the forecast blocks irrigation.
5. Select **Export CSV** to save the readings. Run `Stop-MQTT.bat` when finished.

Open the [Node-RED editor](http://127.0.0.1:1880/) to inspect the flow. The local links require the containers to be running.

## Observed scenarios

| Test | Simulated input | Observed response |
|---|---|---|
| [Dry soil in Wokwi](docs/dry.webp) | Soil 1,101 ADC, light 2,402 ADC, no rain | Pump on |
| [Wet soil](docs/wet.webp) | Soil 2,150 ADC | Pump off |
| [Rain expected](docs/rain.webp) | Soil 1,100 ADC, forecast enabled | Pump off |
| [Low light](docs/light.webp) | Light 300 ADC | Grow light on, pump off |
| [Hot afternoon](docs/heat.webp) | Temperature 36 °C | Fan on |

The automatic pump rule requires soil below 1,500 ADC, light above 500 ADC and no forecast rain. The fan starts at 32 °C. The grow light switches on at 500 ADC or below. ADC values are raw simulated readings.

## How the simulations work

Node-RED serves the dashboard and runs a virtual greenhouse. Mosquitto carries commands on `farm/node1/control`, sensor readings on `farm/node1/data` and pump status on `farm/node1/status`.

![Node-RED flow showing the virtual greenhouse and MQTT connections](docs/flow.webp)

The [Wokwi folder](Wokwi/) contains the separate ESP32 simulation. Copy the sketch and circuit diagram into an [ESP32 project](https://wokwi.com/projects/new/esp32), install the listed libraries and open the Serial Monitor at 115200 baud. Adjust the simulated soil and light inputs to observe the JSON output.

The [wet-soil comparison](docs/comparison.webp) shows different sensor values in the two simulations. The Wokwi output reports the pump off. Live synchronization between Wokwi and Node-RED has not been verified. Water usage is an estimate based on simulated pump runtime.
