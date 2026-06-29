

#include <Arduino.h>

#include "agv_nvs.h"
#include "utils/agv_utils.h"
#include "utils/agv_logging.h"
// #include <nvs.h>
// #include <nvs_flash.h>

AGV_NVS agv_nvs;

void __setDefaultKeyValue();

void init_agv_namespace()
{
  agv_nvs.begin("agv");
  // agv_nvs.resetNamespace();
  __setDefaultKeyValue();
}

void __setDefaultKeyValue()
{
  agv_nvs.initialSetString("hostname", __getRandomHostname());
  agv_nvs.initialSetBool("isApiProtected", false);
  agv_nvs.initialSetString("apiKey", generateRandomApiKey(16));
}

// Initialisierung des NVS mit einem Namespace
bool AGV_NVS::begin(const String &ns)
{
  if (isInitialized)
  {
    preferences.end();
  }
  isInitialized = preferences.begin(ns.c_str(), false);
  currentNamespace = ns;
  return isInitialized;
}

// Release des aktuellen Namespace
void AGV_NVS::release()
{
  if (isInitialized)
  {
    preferences.end();
    isInitialized = false;
  }
}

// Löschen aller Key-Value-Paare im Namespace
void AGV_NVS::resetNamespace()
{
  if (isInitialized)
  {
    preferences.clear();
  }
}

// Prüfen, ob ein Schlüssel existiert
bool AGV_NVS::hasKey(const String &key)
{
  if (!isInitialized)
    return false;
  return preferences.isKey(key.c_str());
}

// InitialSet method for int
void AGV_NVS::initialSetInt(const String &key, int value)
{
  if (isInitialized && !hasKey(key))
  {
    setInt(key, value);
  }
}

// InitialSet method for float
void AGV_NVS::initialSetFloat(const String &key, float value)
{
  if (isInitialized && !hasKey(key))
  {
    setFloat(key, value);
  }
}

// InitialSet method for String
void AGV_NVS::initialSetString(const String &key, const String &value)
{
  if (isInitialized && !hasKey(key))
  {
    setString(key, value);
  }
}

// InitialSet method for bool
void AGV_NVS::initialSetBool(const String &key, bool value)
{
  if (isInitialized && !hasKey(key))
  {
    setBool(key, value);
  }
}

// InitialSet method for byte
void AGV_NVS::initialSetByte(const String &key, byte value)
{
  if (isInitialized && !hasKey(key))
  {
    setByte(key, value);
  }
}

// InitialSet method for double
void AGV_NVS::initialSetDouble(const String &key, double value)
{
  if (isInitialized && !hasKey(key))
  {
    setDouble(key, value);
  }
}

// Setter für verschiedene Datentypen
void AGV_NVS::setInt(const String &key, int value)
{
  if (isInitialized)
  {
    preferences.putInt(key.c_str(), value);
  }
}

void AGV_NVS::setFloat(const String &key, float value)
{
  if (isInitialized)
  {
    preferences.putFloat(key.c_str(), value);
  }
}

void AGV_NVS::setString(const String &key, const String &value)
{
  if (isInitialized)
  {
    preferences.putString(key.c_str(), value);
  }
}

void AGV_NVS::setBool(const String &key, bool value)
{
  if (isInitialized)
  {
    preferences.putBool(key.c_str(), value);
  }
}

// Set Byte Methode
void AGV_NVS::setByte(const String &key, byte value)
{
  if (isInitialized)
  {
    preferences.putUChar(key.c_str(), value);
  }
}

// Set Double Methode
void AGV_NVS::setDouble(const String &key, double value)
{
  if (isInitialized)
  {
    uint64_t rawValue;
    memcpy(&rawValue, &value, sizeof(value)); // Konvertiere double in uint64_t
    preferences.putULong64(key.c_str(), rawValue);
  }
}

// Getter für int
int AGV_NVS::getInt(const String &key, int defaultValue)
{
  if (!isInitialized)
  {
    logger::warning("NVS", "Fehler: NVS ist nicht initialisiert.");
    return defaultValue;
  }
  if (!hasKey(key))
  {
    logger::warning("NVS", String("Fehler: Schlüssel '") + key + String("' existiert nicht. Rückgabe des Standardwerts."));
    return defaultValue;
  }
  return preferences.getInt(key.c_str(), defaultValue);
}

// Getter für float
float AGV_NVS::getFloat(const String &key, float defaultValue)
{
  if (!isInitialized)
  {
    logger::warning("NVS", "Fehler: NVS ist nicht initialisiert.");
    return defaultValue;
  }
  if (!hasKey(key))
  {
    logger::warning("NVS", String("Fehler: Schlüssel '") + key + String("' existiert nicht. Rückgabe des Standardwerts."));
    return defaultValue;
  }
  return preferences.getFloat(key.c_str(), defaultValue);
}

// Getter für String
String AGV_NVS::getString(const String &key, const String &defaultValue)
{
  if (!isInitialized)
  {
    logger::warning("NVS", "Fehler: NVS ist nicht initialisiert.");
    return defaultValue;
  }
  if (!hasKey(key))
  {
    logger::warning("NVS", String("Fehler: Schlüssel '") + key + String("' existiert nicht. Rückgabe des Standardwerts."));
    return defaultValue;
  }
  return preferences.getString(key.c_str(), defaultValue);
}

// Getter für bool
bool AGV_NVS::getBool(const String &key, bool defaultValue)
{
  if (!isInitialized)
  {
    logger::warning("NVS", "Fehler: NVS ist nicht initialisiert.");
    return defaultValue;
  }
  if (!hasKey(key))
  {
    logger::warning("NVS", String("Fehler: Schlüssel '") + key + String("' existiert nicht. Rückgabe des Standardwerts."));
    return defaultValue;
  }
  return preferences.getBool(key.c_str(), defaultValue);
}

// Getter für byte
byte AGV_NVS::getByte(const String &key, byte defaultValue)
{
  if (!isInitialized)
  {
    Serial.println("Fehler: NVS ist nicht initialisiert.");
    return defaultValue;
  }
  if (!hasKey(key))
  {
    Serial.println("Fehler: Schlüssel '" + key + "' existiert nicht. Rückgabe des Standardwerts.");
    return defaultValue;
  }
  return preferences.getUChar(key.c_str(), defaultValue);
}

// Getter für double
double AGV_NVS::getDouble(const String &key, double defaultValue)
{
  if (!isInitialized)
  {
    Serial.println("Fehler: NVS ist nicht initialisiert.");
    return defaultValue;
  }
  if (!hasKey(key))
  {
    Serial.println("Fehler: Schlüssel '" + key + "' existiert nicht. Rückgabe des Standardwerts.");
    return defaultValue;
  }
  uint64_t rawValue = preferences.getULong64(key.c_str(), 0);
  double value;
  memcpy(&value, &rawValue, sizeof(value)); // Konvertiere uint64_t zurück in double
  return value;
}



// void AGV_NVS::clearAllKeysWithPrefix(const String &prefix)
// {
//   if (!isInitialized) return;

//   // Leeres Prefix => alles löschen ist einfacher/robuster:
//   if (prefix.length() == 0) {
//     preferences.clear();   // löscht kompletten Namespace
//     return;
//   }

//   // NVS-Handle für diesen Namespace öffnen
//   nvs_handle_t handle;
//   esp_err_t err = nvs_open(currentNamespace.c_str(), NVS_READWRITE, &handle);
//   if (err != ESP_OK) {
//     Serial.printf("NVS open('%s') failed: %s\n",
//                   currentNamespace.c_str(), esp_err_to_name(err));
//     return;
//   }

//   // Alle Einträge im Namespace iterieren und bei Prefix-Treffer löschen
//   nvs_iterator_t it = nvs_entry_find(NVS_DEFAULT_PART_NAME,
//                                      currentNamespace.c_str(),
//                                      NVS_TYPE_ANY);
//   while (it) {
//     nvs_entry_info_t info;
//     nvs_entry_info(it, &info);

//     // Iterator vor dem Löschen vorziehen & aktuellen freigeben
//     nvs_iterator_t next = nvs_entry_next(it);
//     nvs_release_iterator(it);

//     if (strncmp(info.key, prefix.c_str(), prefix.length()) == 0) {
//       esp_err_t e2 = nvs_erase_key(handle, info.key);
//       if (e2 != ESP_OK) {
//         Serial.printf("Erase '%s' failed: %s\n", info.key, esp_err_to_name(e2));
//       } else {
//         Serial.printf("Deleted key: %s\n", info.key);
//       }
//     }

//     it = next;
//   }

//   // Änderungen persistieren
//   err = nvs_commit(handle);
//   if (err != ESP_OK) {
//     Serial.printf("NVS commit failed: %s\n", esp_err_to_name(err));
//   }
//   nvs_close(handle);
// }


