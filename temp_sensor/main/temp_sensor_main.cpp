#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/temperature_sensor.h"
#include "driver/gpio.h"

static const char *TAG = "Temp_Sensor";

#define FAN_GPIO GPIO_NUM_36
#define FAN_TRIGGER_TEMP 30.0f   // Temperature threshold in Celsius

extern "C" void app_main(void) {
    // Configure GPIO Pin as output for the fan
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << FAN_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    ESP_LOGI(TAG, "Install temperature sensor, expected temp ranger range: 10~50 ℃");
    temperature_sensor_handle_t temp_sensor = NULL;
    // temperature_sensor_config_t temp_sensor_config = TEMPERATURE_SENSOR_CONFIG_DEFAULT(10, 50);
    temperature_sensor_config_t temp_sensor_config = {
        .range_min = -10,
        .range_max = 80
    };
    ESP_ERROR_CHECK(temperature_sensor_install(&temp_sensor_config, &temp_sensor));

    ESP_LOGI(TAG, "Enable temperature sensor");
    ESP_ERROR_CHECK(temperature_sensor_enable(temp_sensor));

    ESP_LOGI(TAG, "Read temperature");
    float tsens_value;
    while (true) {
        ESP_ERROR_CHECK(temperature_sensor_get_celsius(temp_sensor, &tsens_value));
        ESP_LOGI(TAG, "Temperature value %.02f ℃", tsens_value);
        if(tsens_value > FAN_TRIGGER_TEMP) {
            ESP_LOGW(TAG, "Temperature above %.02f ℃, turning ON fan!", FAN_TRIGGER_TEMP);
            ESP_LOGI(TAG, "Turn On led");
            gpio_set_level(FAN_GPIO, 1);  // Turn ON fan
            vTaskDelay(pdMS_TO_TICKS(3000));
            gpio_set_level(FAN_GPIO, 0); 
            ESP_LOGI(TAG, "Turn Off led");
        } else {
            gpio_set_level(FAN_GPIO, 0);  // Turn OFF fan
        }
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
