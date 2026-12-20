#include <Arduino.h>

struct PinStatus {
  gpio_num_t pin_no;
  int status;
};

static PinStatus statuses[] = {
#if defined(CONFIG_IDF_TARGET_ESP32)
    {GPIO_NUM_0, 0},
    {GPIO_NUM_2, 0},
    {GPIO_NUM_4, 0},
    {GPIO_NUM_5, 0},
    {GPIO_NUM_12, 0},
    {GPIO_NUM_13, 0},
    {GPIO_NUM_14, 0},
    {GPIO_NUM_15, 0},
    {GPIO_NUM_16, 0},
    {GPIO_NUM_17, 0},
    {GPIO_NUM_18, 0},
    {GPIO_NUM_19, 0},
    {GPIO_NUM_21, 0},
    {GPIO_NUM_22, 0},
    {GPIO_NUM_23, 0},
    {GPIO_NUM_25, 0},
    {GPIO_NUM_26, 0},
    {GPIO_NUM_27, 0},
    {GPIO_NUM_31, 0},
    {GPIO_NUM_32, 0},
    {GPIO_NUM_33, 0},
    {GPIO_NUM_34, 0},
    {GPIO_NUM_35, 0},
    {GPIO_NUM_36, 0},
    {GPIO_NUM_39, 0},
#elif defined(CONFIG_IDF_TARGET_ESP32C2)
    {GPIO_NUM_0, 0},
    {GPIO_NUM_1, 0},
    {GPIO_NUM_2, 0},
    {GPIO_NUM_3, 0},
    {GPIO_NUM_4, 0},
    {GPIO_NUM_5, 0},
    {GPIO_NUM_6, 0},
    {GPIO_NUM_7, 0},
    {GPIO_NUM_8, 0},
    {GPIO_NUM_9, 0},
    {GPIO_NUM_10, 0},
    {GPIO_NUM_18, 0},
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
    {GPIO_NUM_0, 0},
    {GPIO_NUM_1, 0},
    {GPIO_NUM_2, 0},
    {GPIO_NUM_3, 0},
    {GPIO_NUM_4, 0},
    {GPIO_NUM_5, 0},
    {GPIO_NUM_6, 0},
    {GPIO_NUM_7, 0},
    {GPIO_NUM_8, 0},
    {GPIO_NUM_9, 0},
    {GPIO_NUM_10, 0},
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
    {GPIO_NUM_0, 0},
    {GPIO_NUM_1, 0},
    {GPIO_NUM_2, 0},
    {GPIO_NUM_3, 0},
    {GPIO_NUM_4, 0},
    {GPIO_NUM_5, 0},
    {GPIO_NUM_6, 0},
    {GPIO_NUM_7, 0},
    {GPIO_NUM_8, 0},
    {GPIO_NUM_9, 0},
    {GPIO_NUM_10, 0},
    {GPIO_NUM_11, 0},
    {GPIO_NUM_12, 0},
    {GPIO_NUM_13, 0},
    {GPIO_NUM_14, 0},
    {GPIO_NUM_15, 0},
    {GPIO_NUM_16, 0},
    {GPIO_NUM_17, 0},
    {GPIO_NUM_18, 0},
    {GPIO_NUM_21, 0},
    {GPIO_NUM_38, 0},
    {GPIO_NUM_39, 0},
    {GPIO_NUM_40, 0},
    {GPIO_NUM_41, 0},
    {GPIO_NUM_42, 0},
#if ARDUINO_USB_CDC_ON_BOOT
    {GPIO_NUM_43, 0},
    {GPIO_NUM_44, 0},
#endif
    {GPIO_NUM_45, 0},
    {GPIO_NUM_46, 0},
    {GPIO_NUM_47, 0},
    {GPIO_NUM_48, 0},
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
    {GPIO_NUM_0, 0},
    {GPIO_NUM_1, 0},
    {GPIO_NUM_2, 0},
    {GPIO_NUM_3, 0},
    {GPIO_NUM_4, 0},
    {GPIO_NUM_5, 0},
    {GPIO_NUM_6, 0},
    {GPIO_NUM_7, 0},
    {GPIO_NUM_8, 0},
    {GPIO_NUM_9, 0},
    {GPIO_NUM_10, 0},
    {GPIO_NUM_11, 0},
    {GPIO_NUM_15, 0},
    {GPIO_NUM_16, 0},
    {GPIO_NUM_17, 0},
    {GPIO_NUM_18, 0},
    {GPIO_NUM_19, 0},
    {GPIO_NUM_20, 0},
    {GPIO_NUM_21, 0},
    {GPIO_NUM_22, 0},
    {GPIO_NUM_23, 0}
#elif defined(CONFIG_IDF_TARGET_ESP32H2)
    {GPIO_NUM_0, 0},
    {GPIO_NUM_1, 0},
    {GPIO_NUM_2, 0},
    {GPIO_NUM_3, 0},
    {GPIO_NUM_4, 0},
    {GPIO_NUM_5, 0},
    {GPIO_NUM_8, 0},
    {GPIO_NUM_9, 0},
    {GPIO_NUM_10, 0},
    {GPIO_NUM_11, 0},
    {GPIO_NUM_12, 0},
    {GPIO_NUM_22, 0},
    {GPIO_NUM_23, 0},
    {GPIO_NUM_24, 0},
    {GPIO_NUM_25, 0},
#else
#error Unsupported ESP32 target
#endif
};

static constexpr size_t pin_count = sizeof(statuses) / sizeof(statuses[0]);

void setup()
{
  Serial.begin(115200);
  for (size_t i = 0; i < pin_count; i++)
  {
    pinMode(statuses[i].pin_no, INPUT_PULLUP);
    statuses[i].status = digitalRead(statuses[i].pin_no);
  }
  Serial.println("init");
}

void loop()
{
  for (size_t i = 0; i < pin_count; i++)
  {
    int value = digitalRead(statuses[i].pin_no);
    if (value != statuses[i].status)
    {
      statuses[i].status = value;
      if (value == 0)
      {
        Serial.printf("%d L\r\n", statuses[i].pin_no);
      }
      else
      {
        Serial.printf("%d H\r\n", statuses[i].pin_no);
      }
    }
  }

  char buf[256];
  int n = Serial.read(buf, 256);
  if (n > 0)
  {
    Serial.printf("RX: %s\r\n", buf);
  }

  delay(100);
}
