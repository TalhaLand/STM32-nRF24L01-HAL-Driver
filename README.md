# STM32 nRF24L01 HAL Driver

STM32F401RE üzerinde nRF24L01 modülüyle SPI üzerinden veri göndermek ve almak için hazırlanmış bir sürücü çalışmasıdır. Depodaki `nrf24l01.c` ve `nrf24l01.h` dosyaları; modülün TX/RX ayarlarını, RF kanalı ve yeniden gönderme ayarlarını, durum bayraklarını ve veri alışverişini yönetir.

Bu depo yalnızca sürücü dosyalarını içerir. Kullanım için STM32 HAL ile oluşturulmuş bir projeye, uygun `main.h` pin tanımlarına ve çevre birimi ayarlarına ihtiyaç vardır.

## Donanım bağlantıları

Aşağıdaki pinler, sürücünün geliştirildiği STM32F401RE projesindeki bağlantılardır:

| nRF24L01 pini | STM32F401RE pini | Görevi |
| --- | --- | --- |
| VCC | 3.3 V | Modül beslemesi |
| GND | GND | Ortak toprak |
| SCK | PA5 | SPI1 saat sinyali |
| MISO | PA6 | SPI1 veri girişi |
| MOSI | PA7 | SPI1 veri çıkışı |
| CSN | PA4 | Yazılım kontrollü SPI seçim pini |
| CE | PB3 | Radyo çalışma kontrolü |

USART2 TX/RX için sırasıyla PA2 ve PA3 kullanılmıştır. Sürücü, işlem durumlarını ve hata mesajlarını `huart2` üzerinden iletir. nRF24L01 modülünün `IRQ` pini bu sürücüde kullanılmaz.

![STM32F401RE pin yapılandırması](Ekran%20g%C3%B6r%C3%BCnt%C3%BCs%C3%BC%202026-12-02%20183631.png)

> nRF24L01 modülünü 3.3 V ile besleyin; VCC pinine 5 V bağlamayın.

## SPI1 ayarları

STM32CubeMX üzerinde SPI1, **Full-Duplex Master** olarak yapılandırılmıştır. Kullanılan ayarlar:

| Ayar | Değer |
| --- | --- |
| Veri boyutu | 8 bit |
| Bit sırası | MSB first |
| Baud rate prescaler | 16 |
| Clock polarity (CPOL) | Low |
| Clock phase (CPHA) | 1 Edge |
| NSS | Software |
| CRC calculation | Disabled |

CSN pini SPI donanımının NSS çıkışı yerine GPIO çıkışı olarak kontrol edilir.

![SPI1 yapılandırması](Ekran%20g%C3%B6r%C3%BCnt%C3%BCs%C3%BC%202026-12-02%20183645.png)

## Projeye ekleme

1. `nrf24l01.c` dosyasını STM32CubeIDE projenizin `Core/Src` klasörüne, `nrf24l01.h` dosyasını `Core/Inc` klasörüne ekleyin.
2. SPI1, USART2 ve GPIO pinlerini yukarıdaki ayarlara göre yapılandırın. `main.h` içinde `CSN_Pin`, `CSN_GPIO_Port`, `CE_Pin` ve `CE_GPIO_Port` tanımlarının oluştuğunu kontrol edin.
3. Çevre birimleri başlatıldıktan sonra SPI tutamacını `nrf_t` yapısına bağlayıp modülü TX veya RX modunda başlatın:

```c
#include "nrf24l01.h"

nrf_t nrf;

/* MX_GPIO_Init(), MX_SPI1_Init() ve MX_USART2_UART_Init() sonrasında */
nrf.hspi = &hspi1;
nrf_init(&nrf, tx_mode, 10);   /* Alıcı için rx_mode seçilir. */
```

İki modülün haberleşebilmesi için RF kanalı ve diğer radyo ayarları iki tarafta da uyumlu olmalıdır. `nrf_init()` fonksiyonundaki son parametre RF kanal numarasıdır; örnekte `10` kullanılmıştır.

## Temel fonksiyonlar

| Fonksiyon | Görevi |
| --- | --- |
| `nrf_init(&nrf, mode, channel)` | Modülü TX veya RX modunda yapılandırır. |
| `send_data(&nrf, data, length)` | En fazla 32 bayt veri gönderir; başarıda `1`, başarısızlıkta `0` döndürür. |
| `receive_Data(&nrf)` | Gelen paketi `nrf.receive_data` dizisine okur; paket alındığında `1` döndürür. |
| `status_clear(&nrf, flag)` | RX, TX veya yeniden gönderme durum bayraklarını temizler. |
| `clear_Tx_fifo(&nrf)` / `clear_rx_fifo(&nrf)` | İlgili FIFO içeriğini temizler. |

Alınan verinin uzunluğu `nrf.receve_Data_lenght` alanında tutulur. `receive_data` bir bayt dizisidir; metin olarak kullanılacaksa alınan uzunluğa göre ayrıca sonlandırılmalıdır.

## Depo içeriği

```text
STM32-nRF24L01-HAL-Driver/
├── nrf24l01.c
├── nrf24l01.h
├── Ekran görüntüsü 2026-12-02 183631.png
├── Ekran görüntüsü 2026-12-02 183645.png
└── README.md
```

Bu sürücü bir geliştirme çalışmasıdır. Farklı STM32 kartlarında kullanırken GPIO eşlemesini ve çevre birimi ayarlarını kendi projenize göre düzenleyin.
