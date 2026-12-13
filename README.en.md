# MEDSENSOR

MEDSENSOR is a C++ and Qt desktop application for simulating and visualizing physiological time series. Create user profiles, assign virtual sensors, and watch the charts update as the simulation generates new readings. The demo uses synthetic data and runs without physical sensors.

## Features

- Create, edit, and delete user profiles with a name and age.
- Add, rename, and remove sensors assigned to each profile.
- Search for users and sensors by name or ID, and filter sensors by type.
- Start and stop the simulation for the selected sensor. The demo generates roughly one sample per second, with each sample advancing the simulated clock by one minute.
- Save profiles, sensors, and readings to a local JSON file and reopen it in the application.

| Virtual sensor | Chart series | Unit |
| --- | --- | --- |
| Heart rate | Heart rate | bpm |
| Blood oxygen | Oxygen saturation (SpO₂) | % |
| Blood pressure | Systolic and diastolic pressure | mmHg |

## Build and run

The project uses **C++17**, **qmake**, **Qt Widgets**, and **Qt Charts**. The project archive includes a build configuration for **Qt 6.7.2 Desktop with 64-bit MinGW** on Windows.

1. Install Qt 6 Desktop, Qt Charts, and a C++17 compiler compatible with your Qt kit. On Windows, you can use the 64-bit MinGW Desktop kit.
2. Open [`PROGETTOPAO/PROGETTOPAO.pro`](PROGETTOPAO/PROGETTOPAO.pro) in Qt Creator.
3. Select the Desktop kit and configure a fresh local build directory.
4. Click **Run** to build the application and open the **Health Monitoring System** window.

## Try the simulation

1. Open **User → Create User**, enter a sample name and age, and confirm.
2. Click **Show Charts** on the new user profile.
3. Click **Add Sensor**, select a sensor type, and give it a name.
4. Select the sensor and click **Start**. Wait a few seconds for samples to appear on the chart, then click **Stop**.
5. Choose **File → Save As** to save the JSON file. Use **File → Open** to load it again.

## Project structure

| Path | Responsibility |
| --- | --- |
| [`PROGETTOPAO/main.cpp`](PROGETTOPAO/main.cpp) | Initializes Qt and opens the main window. |
| [`PROGETTOPAO/model/`](PROGETTOPAO/model/) | Defines user profiles, sensors, and readings. `AppDataManager` handles search and JSON persistence, `SensorFactory` creates sensors, and `DemoSimulation` generates samples on a dedicated thread. |
| [`PROGETTOPAO/view/`](PROGETTOPAO/view/) | Contains the main window, search panels, dialogs, and charts. `GraphGeneratorVisitor` uses the Visitor pattern to build the appropriate chart series for each sensor type. |

The model represents sensor types and their readings through the `Sensor` and `DataPoint` class hierarchies. The JSON file stores profiles in a top-level `users` array, with each profile containing its sensors and recorded readings.
