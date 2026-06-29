

#ifndef __AGV_NVSINFO_H
#define __AGV_NVSINFO_H

#ifndef AGV_NVS_H
#define AGV_NVS_H

#include <Arduino.h>
#include <Preferences.h>

class AGV_NVS;
extern AGV_NVS agv_nvs;

void init_agv_namespace();

class AGV_NVS
{
private:
	Preferences preferences;
	String currentNamespace;
	bool isInitialized = false;

public:
	// Initialisierung des NVS mit einem Namespace
	bool begin(const String &ns);

	// Release des aktuellen Namespace
	void release();

	// Löschen aller Key-Value-Paare im Namespace
	void resetNamespace(); // Hinzugefügt

	// Prüfen, ob ein Schlüssel existiert
	bool hasKey(const String &key);

	void initialSetInt(const String &key, int value);
	void initialSetFloat(const String &key, float value);
	void initialSetString(const String &key, const String &value);
	void initialSetBool(const String &key, bool value);
	void initialSetByte(const String &key, byte value);
	void initialSetDouble(const String &key, double value);

	// Setter für verschiedene Datentypen
	void setInt(const String &key, int value);
	void setFloat(const String &key, float value);
	void setString(const String &key, const String &value);
	void setBool(const String &key, bool value);
	void setByte(const String &key, byte value);
	void setDouble(const String &key, double value);

	// Getter für verschiedene Datentypen mit Standardwert
	int getInt(const String &key, int defaultValue = 0);
	float getFloat(const String &key, float defaultValue = 0.0);
	String getString(const String &key, const String &defaultValue = "");
	bool getBool(const String &key, bool defaultValue = false);
	byte getByte(const String &key, byte defaultValue = 0);
	double getDouble(const String &key, double defaultValue = 0.0);

	//void clearAllKeysWithPrefix(const String &prefix);
};

#endif // AGV_NVS_H

// void agv_nvs_printInfo();

// void agv_nvs_printNamespacesAndKey();
// void agv_nvs_printNamespacesKeysAndValues();

#endif