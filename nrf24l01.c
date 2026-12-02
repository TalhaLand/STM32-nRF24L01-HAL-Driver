#include "nrf24l01.h"



void nrf_init(nrf_t *nrf, tx_rx_mode_select mode,  uint8_t rf_ch_Mhz_value)
{

	nrf->rf_channel_setting_value = rf_ch_Mhz_value;

	HAL_Delay(375);

	nrf_config_settings(nrf, mode);

	enable_rx_adresses(nrf);

	setup_of_automatic_Retransmission(nrf);

	rf_ch_config(nrf, rf_ch_Mhz_value);

	rf_setup(nrf);

	status_clear(nrf, clear_all);

	uint8_t feature_adresi = FEATURE;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &feature_adresi, 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->feature_value, 1, 100);
	CSN_High();

	if (nrf->feature_value != 0x07)
	{
	    feature_and_avtivite(nrf);
	}

	enable_Dynamic_PayLoad(nrf);

}


void nrf_config_settings(nrf_t *nrf , tx_rx_mode_select mode)
{

	uint8_t config_address = (W_REGISTER | config);
	uint8_t mode_address[2];

	switch (mode)
	{
		case tx_mode:
			CSN_low();
			mode_address[0] = config_address;
			mode_address[1] = 0x7E;

			HAL_SPI_Transmit(nrf->hspi, mode_address, 2, 100);

			HAL_Delay(200);
			CSN_High();



			CSN_low();
			mode_address[0] = config;

			HAL_SPI_Transmit(nrf->hspi, &mode_address[0], 1, 100);
			HAL_SPI_Receive(nrf->hspi, &nrf->config_sec_tx, 1, 100);


			HAL_Delay(200);
			CSN_High();


			if(nrf->config_sec_tx == mode_address[1])
			{
				HAL_UART_Transmit(uart,  (uint8_t*)"nrf_config_settings tx_mode address iletildi ve kontrol edildi\r\n", strlen("nrf_config_settings tx_mode address iletildi ve kontrol edildi\r\n"), 100);
			}
			else
			{
				HAL_UART_Transmit(uart,  (uint8_t*)"nrf_config_settings tx_mode address hata\r\n", strlen("nrf_config_settings tx_mode address hata\r\n"), 100);
			}
			break;


		case rx_mode:

			CSN_low();
			mode_address[0] = config_address;
			mode_address[1] = 0x7F;
			HAL_SPI_Transmit(nrf->hspi, mode_address, 2, 100);

			HAL_Delay(200);
			CSN_High();



			CSN_low();
			mode_address[0] = config;
			HAL_SPI_Transmit(nrf->hspi, &mode_address[0], 1, 100);
			HAL_SPI_Receive(nrf->hspi, &nrf->config_sec_rx, 1, 100);

			HAL_Delay(200);
			CSN_High();



			if(nrf->config_sec_rx == mode_address[1])
			{
				HAL_UART_Transmit(uart,  (uint8_t*)"nrf_config_settings rx_mode address iletildi ve kontrol edildi\r\n", strlen("nrf_config_settings rx_mode address iletildi ve kontrol edildi\r\n"), 100);
			}
			else
			{
				HAL_UART_Transmit(uart,  (uint8_t*)"nrf_config_settings rx_mode address hata\r\n", strlen("nrf_config_settings rx_mode address hata\r\n"), 100);
			}

		break;

		default:
			break;
	}

}

void enable_rx_adresses(nrf_t *nrf)
{
		uint8_t gidecek_adres[2] = {W_REGISTER | Enabled_RX_Addresses , 0x3F};

		CSN_low();
		HAL_SPI_Transmit(nrf->hspi, gidecek_adres, 2, 100);
		CSN_High();

		gidecek_adres[0] = Enabled_RX_Addresses;

		CSN_low();
		HAL_SPI_Transmit(nrf->hspi, &gidecek_adres[0], 1, 100);
		HAL_SPI_Receive(nrf->hspi, &nrf->En_rx_add_sec, 1, 100);
		CSN_High();


		if(nrf->En_rx_add_sec == gidecek_adres[1])
		{
			HAL_UART_Transmit(uart, (uint8_t*)"enable_rx_adresses duzgun\r\n", strlen("enable_rx_adresses duzgun\r\n"), 100);
		}
		else
		{
			HAL_UART_Transmit(uart, (uint8_t*)"enable_rx_adresses hata\r\n", strlen("enable_rx_adresses hata\r\n"), 100);
		}
}

void setup_of_automatic_Retransmission(nrf_t *nrf)
{
	uint8_t gidecek_adres[2] = { W_REGISTER | Setup_of_Automatic_Retransmission , 0xFF};

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, gidecek_adres, 2, 100);
	CSN_High();


	gidecek_adres[0] = Setup_of_Automatic_Retransmission;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &gidecek_adres[0], 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->setup_of_auto_Retx, 1, 100);
	CSN_High();

	if(nrf->setup_of_auto_Retx == gidecek_adres[1])
	{
		HAL_UART_Transmit(uart, (uint8_t*)"setup_of_automatic_Retransmission duzgun\r\n", strlen("setup_of_automatic_Retransmission duzgun\r\n"), 100);
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"setup_of_automatic_Retransmission hata\r\n", strlen("setup_of_automatic_Retransmission hata\r\n"), 100);
	}

}


void rf_ch_config(nrf_t *nrf, uint8_t rf_ch)
{
	uint8_t gidecek_adres[2] = { W_REGISTER | RF_CH , rf_ch};


	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, gidecek_adres, 2, 100);
	CSN_High();

	gidecek_adres[0] = RF_CH;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &gidecek_adres[0], 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->rf_ch_sec, 1, 100);
	CSN_High();

	if(nrf->rf_ch_sec == gidecek_adres[1])
	{
		HAL_UART_Transmit(uart, (uint8_t*)"setup_rf_ch duzgun\r\n", strlen("setup_rf_ch duzgun\r\n"), 100);
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"setup_rf_ch hata\r\n", strlen("setup_rf_ch hata\r\n"), 100);
	}

}


void rf_setup(nrf_t *nrf)
{

	uint8_t gidecek_adres[2] = { W_REGISTER | RF_SETUP , 0x0f};


	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, gidecek_adres, 2, 100);
	CSN_High();

	gidecek_adres[0] = RF_SETUP;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &gidecek_adres[0], 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->rf_setup_sec, 1, 100);
	CSN_High();

	if(nrf->rf_setup_sec == gidecek_adres[1])
	{
		HAL_UART_Transmit(uart, (uint8_t*)"rf_setup duzgun\r\n", strlen("rf_setup duzgun\r\n"), 100);
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"rf_setup hata\r\n", strlen("rf_setup hata\r\n"), 100);
	}
}

void status(nrf_t *nrf)
{
	uint8_t gidecek_adres = STATUS;

	CSN_low();
	HAL_SPI_TransmitReceive(nrf->hspi, &gidecek_adres, &nrf->status, 1, 100);
	CSN_High();
}

void status_clear(nrf_t *nrf, status_clear_t status_clear)
{

	uint8_t clear_mode[2];

	clear_mode[0] =  (W_REGISTER | 0x07);

	switch (status_clear)
	{
		case RX_DR_clear:
			clear_mode[1] = 0x40;
			CSN_low();
			HAL_SPI_Transmit(nrf->hspi, clear_mode, 2, 100);
			CSN_High();

			status(nrf);

			if((nrf->status & (1<<6)) == 0)
			{
				HAL_UART_Transmit(uart, (uint8_t*)"RX_DR temizlendi\r\n", strlen("RX_DR temizlendi\r\n"), 100);
			}
			else
			{
				HAL_UART_Transmit(uart, (uint8_t*)"RX_DR temizlenmedi\r\n", strlen("RX_DR temizlenmedi\r\n"), 100);
			}
			break;

		case TX_DS_clear:
			clear_mode[1] = 0x20;
			CSN_low();
			HAL_SPI_Transmit(nrf->hspi, clear_mode, 2, 100);
			CSN_High();

			status(nrf);

			if((nrf->status & (1<<5)) == 0)
			{
				HAL_UART_Transmit(uart, (uint8_t*)"TX_DR temizlendi\r\n", strlen("TX_DR temizlendi\r\n"), 100);
			}
			else
			{
				HAL_UART_Transmit(uart, (uint8_t*)"TX_DR temizlenmedi\r\n", strlen("TX_DR temizlenmedi\r\n"), 100);
			}
			break;

		case MAX_RT_clear:
			clear_mode[1] = 0x10;
			CSN_low();
			HAL_SPI_Transmit(nrf->hspi, clear_mode, 2, 100);
			CSN_High();

			status(nrf);

			if((nrf->status & (1<<4)) == 0)
			{
				HAL_UART_Transmit(uart, (uint8_t*)"MAX_RT temizlendi\r\n", strlen("MAX_RT temizlendi\r\n"), 100);
			}
			else
			{	HAL_UART_Transmit(uart, (uint8_t*)"MAX_RT temizlenmedi\r\n", strlen("MAX_RT temizlenmedi\r\n"), 100);

			}
			break;

		case clear_all:
			clear_mode[1] = 0x70;
			CSN_low();
			HAL_SPI_Transmit(nrf->hspi, clear_mode, 2, 100);
			CSN_High();

			status(nrf);

			if((nrf->status & 0x70) == 0)
			{
				HAL_UART_Transmit(uart, (uint8_t*)"status temizlendi\r\n", strlen("status temizlendi\r\n"), 100);
			}
			else
			{
				HAL_UART_Transmit(uart, (uint8_t*)"status temizlenmedi\r\n", strlen("status temizlenmedi\r\n"), 100);
			}
			break;

		default:
			break;
	}


}


void fifo_status_t(nrf_t *nrf)
{

	uint8_t giden_veri[2];

	giden_veri[0] = FIFO_STATUS;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &giden_veri[0] , 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->fifo_status_value, 1, 100);
	CSN_High();

}



void feature_and_avtivite(nrf_t *nrf)
{

	uint8_t giden_veri[2] = {ACTIVATE , 0x73};

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, giden_veri, 2, 100);
	CSN_High();



	giden_veri[0] = (W_REGISTER | FEATURE);
	giden_veri[1] = 0x07;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, giden_veri, 2, 100);

	CSN_High();

	giden_veri[0] = FEATURE;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &giden_veri[0], 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->feature_value, 1, 100);
	CSN_High();

	if(nrf->feature_value == giden_veri[1])
	{
		HAL_UART_Transmit(uart, (uint8_t*)"feature kodu duzgun\r\n", strlen("feature kodu duzgun	\r\n"), 100);
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"feature kodu hata\r\n", strlen("feature kodu hata\r\n"), 100);

	}

}

void enable_Dynamic_PayLoad(nrf_t *nrf)
{
	uint8_t gidecek_Veri[2] = {W_REGISTER | Enable_dynamic_payload_length , 0x3f};

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, gidecek_Veri, 2, 100);
	CSN_High();

	gidecek_Veri[0] = Enable_dynamic_payload_length;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &gidecek_Veri[0], 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->en_dynamic_sec, 1, 100);
	CSN_High();

	if(nrf->en_dynamic_sec != gidecek_Veri[1])
	{
		HAL_UART_Transmit(uart, (uint8_t*)"enable_Dynamic_PayLoad hata\r\n", strlen("enable_Dynamic_PayLoad hata\r\n"), 110);
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"enable_Dynamic_PayLoad duzgun\r\n", strlen("enable_Dynamic_PayLoad duzgun\r\n"), 110);
	}

}



uint8_t send_data(nrf_t *nrf, uint8_t *message, uint8_t lenght)
{

	status_clear(nrf, clear_all);

	clear_Tx_fifo(nrf);

	rf_channel_control(nrf);

	uint8_t gidecek_veri = W_TX_PAYLOAD;

		CE_High();


		if(lenght == 0)
		{
			CE_low();
			return 0;
		}
		if(lenght > yazma_boyut)
		{
			HAL_UART_Transmit(uart, (uint8_t*)"Mesaj cok uzun\r\n", strlen("Mesaj cok uzun\r\n"), 100);

			CE_low();
			return 0;
		}

		CSN_low();
		HAL_SPI_Transmit(nrf->hspi, &gidecek_veri, 1 , 100);
		HAL_SPI_Transmit(nrf->hspi, message, lenght, 100);
		CSN_High();

		uint32_t gecici_zaman = HAL_GetTick();

		while((HAL_GetTick() - gecici_zaman < 100) && ((nrf->status & (1<<5)) == 0) && ((nrf->status & (1<<4)) == 0))
		{

			status(nrf);
			HAL_Delay(1);

		}

		CE_low();

		fifo_status_t(nrf);

		if((nrf->fifo_status_value & (1 << 5)) )
		{
			HAL_UART_Transmit(uart, (uint8_t*)"3 paket dolu \r\n", strlen("3 paket dolu \r\n"), 100);

		}
		else
		{
			HAL_UART_Transmit(uart, (uint8_t*)"FIFO dolu degil\r\n", strlen("FIFO dolu degil\r\n"), 100);
		}


		if((nrf->fifo_status_value & (1 << 4)) == 0)
		{
			HAL_UART_Transmit(uart, (uint8_t*)"veri var \r\n", strlen("veri var \r\n"), 100);
		}


		if((nrf->status & (1 << 4)))
		{
			HAL_UART_Transmit(uart, (uint8_t*)"maksimum sayida yeniden gonderme denendi \r\n", strlen("maksimum sayida yeniden gonderme denendi \r\n"), 100);
			status_clear(nrf, MAX_RT_clear);
			return 0;
		}
		if((nrf->status & (1 << 5)))
		{

			HAL_UART_Transmit(uart, (uint8_t*)"mesaj iletildi \r\n", strlen("mesaj iletildi \r\n"), 100);
			status_clear(nrf, TX_DS_clear);
			return 1;
		}

		return 0;

}

void clear_Tx_fifo(nrf_t *nrf)
{
	uint8_t gidecek_Veri = FLUSH_TX;

	CSN_low();

	HAL_SPI_TransmitReceive(nrf->hspi, &gidecek_Veri, &nrf->tx_fifo_celar_status, 1, 100);

	CSN_High();

	if((nrf->tx_fifo_celar_status & 1) != 0)
	{
		HAL_UART_Transmit(uart, (uint8_t*)"tx fifo temizlenemedi\r\n", strlen("tx fifo temizlenemedi\r\n"), 100);
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"tx fifo temizlendi\r\n", strlen("tx fifo temizlendi\r\n"), 100);
	}
}


uint8_t receive_Data(nrf_t *nrf)
{

	rf_channel_control(nrf);

	status(nrf);
	fifo_status_t(nrf);

	CE_High();


	if(((nrf->fifo_status_value & 1) != 1) || ((nrf->status & (1<<6)) != 0))
	{

		status_clear(nrf, clear_all);


		uint8_t gidecek_veri[2] = {read_rx_payload_widht , 0xff};
		uint8_t gelen_Veri[2];


		CSN_low();

		HAL_SPI_TransmitReceive(nrf->hspi, gidecek_veri, gelen_Veri, 2, 100);

		nrf->status 			= gelen_Veri[0];
		nrf->receve_Data_lenght = gelen_Veri[1];

		CSN_High();

		gidecek_veri[0] = R_RX_PAYLOAD;

		if(nrf->receve_Data_lenght <= 32 && nrf->receve_Data_lenght > 0)
		{
			CSN_low();
			HAL_SPI_Transmit(nrf->hspi, &gidecek_veri[0], 1, 100);
			HAL_SPI_Receive(nrf->hspi, nrf->receive_data, nrf->receve_Data_lenght, 100);
			CSN_High();
			fifo_status_t(nrf);



			return 1;

		}
		else if(nrf->receve_Data_lenght == 0)
		{
			HAL_UART_Transmit(uart, (uint8_t*)"Mesaj yok \r\n", strlen("Mesaj yok \r\n"), 100);

			return 0;
		}
		else
		{
			HAL_UART_Transmit(uart, (uint8_t*)"Bozuk veya fazla mesaj boyutu\r\n", strlen("Bozuk veya fazla mesaj boyutu\r\n"), 100);
			clear_rx_fifo(nrf);
			return 0;

		}



		if((nrf->fifo_status_value & 1) == 1)
		{
			HAL_UART_Transmit(uart, (uint8_t*)"rx fifo bos \r\n", strlen("rx fifo bos \r\n"), 100);
		}
		else
		{
			HAL_UART_Transmit(uart, (uint8_t*)"rx fifo dolu \r\n", strlen("rx fifo dolu \r\n"), 100);

		}
		return 1;
	}
	else
	{
		HAL_UART_Transmit(uart, (uint8_t*)"rx fifo bos \r\n", strlen("rx fifo bos \r\n"), 100);
		return 0;
	}
}


void clear_rx_fifo(nrf_t *nrf)
{

	uint8_t rx_fifo_delete = FLUSH_RX;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &rx_fifo_delete, 1, 100);
	CSN_High();
}

void rf_channel_control(nrf_t *nrf)
{
	uint8_t gidecek_adres = RF_CH;
	uint8_t gidecek_adres2 = RF_SETUP ;
	uint8_t gecici;

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &gidecek_adres, 1, 100);
	HAL_SPI_Receive(nrf->hspi, &nrf->rf_ch_sec, 1, 100);
	CSN_High();

	CSN_low();
	HAL_SPI_Transmit(nrf->hspi, &gidecek_adres2, 1, 100);
	HAL_SPI_Receive(nrf->hspi, &gecici, 1, 100);
	CSN_High();

	if(nrf->rf_ch_sec != nrf->rf_channel_setting_value)
	{
		HAL_UART_Transmit(uart, (uint8_t*)"rf_ch Mhz ayarlarinda hata, duzeltiliyor\r\n", strlen("rf_ch Mhz ayarlarinda hata, duzeltiliyor\r\n"), 100);
		rf_ch_config(nrf, nrf->rf_channel_setting_value);
	}

	if(gecici != nrf->rf_setup_sec)
	{
		HAL_UART_Transmit(uart, (uint8_t*)"rf_setup Mhz ayarlarinda hata, duzeltiliyor\r\n", strlen("rf_setup Mhz ayarlarinda hata, duzeltiliyor\r\n"), 100);
		rf_setup(nrf);
	}


}
















void CSN_low(void)
{
	HAL_GPIO_WritePin(CSN_GPIO_Port, CSN_Pin, GPIO_PIN_RESET);
}

void CSN_High(void)
{
	HAL_GPIO_WritePin(CSN_GPIO_Port, CSN_Pin, GPIO_PIN_SET);
}
void CE_low(void)
{
	HAL_GPIO_WritePin(CE_GPIO_Port, CE_Pin, GPIO_PIN_RESET);
}
void CE_High(void)
{
	HAL_GPIO_WritePin(CE_GPIO_Port, CE_Pin, GPIO_PIN_SET);
}
