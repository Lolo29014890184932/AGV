import re
from datetime import datetime

# Datei, die aktualisiert werden soll
VERSION_FILE_PATH = "src/agv_version.h"

# Versionsmuster definieren
VERSION_PATTERN = re.compile(r'#define AGV_VERSION\s+"(\d+)\.(\d+)\.(\d+)"')
PREVIOUS_VERSION_PATTERN = re.compile(r'// previous version nummer: (\d+\.\d+\.\d+)')

def update_version_file():
    print("Running updateVersion.py...")  # Debugging: Start des Skripts anzeigen
    
    # Dateiinhalt einlesen
    try:
        with open(VERSION_FILE_PATH, "r") as file:
            content = file.readlines()
    except FileNotFoundError:
        print(f"Fehler: Datei {VERSION_FILE_PATH} wurde nicht gefunden.")
        return

    new_content = []
    major, minor, patch = 0, 0, 0
    
    # Aktuelles Datum und Uhrzeit für die Build-Informationen
    build_date = datetime.now().strftime("%y-%m-%d")
    build_time = datetime.now().strftime("%H:%M")
    build_timestamp = f"{build_date} {build_time}"

    # Dateiinhalt Zeile für Zeile verarbeiten
    for line in content:

        # Versionsnummer suchen und Patch erhöhen
        match = VERSION_PATTERN.search(line)
        if match:
            major, minor, patch = map(int, match.groups())
            patch += 1  # Patchnummer erhöhen
            new_version = f'{major}.{minor}.{patch}'
            new_content.append(f'        #define AGV_VERSION "{new_version}"\n')
        elif "#define AGV_BUILD_TIMESTAMP" in line:
            new_content.append(f'        #define AGV_BUILD_TIMESTAMP "{build_timestamp}"\n')
        elif "#define AGV_BUILD_DATE" in line:
            new_content.append(f'        #define AGV_BUILD_DATE "{build_date}"\n')
        elif "#define AGV_BUILD_TIME" in line:
            new_content.append(f'        #define AGV_BUILD_TIME "{build_time}"\n')
        else:
            new_content.append(line)  # Unveränderte Zeilen hinzufügen

    # Aktualisierten Inhalt in die Datei schreiben
    with open(VERSION_FILE_PATH, "w") as file:
        file.writelines(new_content)

    print(f"Version updated to {major}.{minor}.{patch} with timestamp {build_timestamp}")



update_version_file()
