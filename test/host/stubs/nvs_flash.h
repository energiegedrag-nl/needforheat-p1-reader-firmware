#pragma once
// NVS on the host: a map that, like the real one, refuses keys longer than 15 characters.
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
typedef int esp_err_t;
typedef int nvs_handle_t;
enum { ESP_OK = 0, ESP_ERR_NVS_NOT_FOUND = 1, ESP_ERR_NVS_KEY_TOO_LONG = 2 };
enum nvs_open_mode_t { NVS_READONLY, NVS_READWRITE };
inline std::map<std::string, int32_t> g_nvs;
inline int g_nvsErrors = 0;
inline const char *esp_err_to_name(esp_err_t) { return "error"; }
inline esp_err_t nvs_check(const char *key)
{
    if (strlen(key) <= 15) return ESP_OK;
    g_nvsErrors++;
    return ESP_ERR_NVS_KEY_TOO_LONG;
}
inline esp_err_t nvs_open(const char *, nvs_open_mode_t, nvs_handle_t *h) { *h = 1; return ESP_OK; }
inline void nvs_close(nvs_handle_t) {}
inline esp_err_t nvs_commit(nvs_handle_t) { return ESP_OK; }
inline esp_err_t nvs_get_i32(nvs_handle_t, const char *key, int32_t *out)
{
    if (nvs_check(key) != ESP_OK) return ESP_ERR_NVS_KEY_TOO_LONG;
    auto it = g_nvs.find(key);
    if (it == g_nvs.end()) return ESP_ERR_NVS_NOT_FOUND;
    *out = it->second;
    return ESP_OK;
}
inline esp_err_t nvs_set_i32(nvs_handle_t, const char *key, int32_t value)
{
    if (nvs_check(key) != ESP_OK) return ESP_ERR_NVS_KEY_TOO_LONG;
    g_nvs[key] = value;
    return ESP_OK;
}
inline esp_err_t nvs_erase_key(nvs_handle_t, const char *key)
{
    if (nvs_check(key) != ESP_OK) return ESP_ERR_NVS_KEY_TOO_LONG;
    return g_nvs.erase(key) ? ESP_OK : ESP_ERR_NVS_NOT_FOUND;
}
