ifeq ($(CONFIG_ARCH_ARM_CORTEX_A7),y)
MULTIMEDIA_LIBS_DIR := components/aw/multimedia/lib_a7
SPEEX_LIBS_DIR := components/thirdparty/speex/libs/lib_a7
else ifeq ($(CONFIG_ARCH_ARM_CORTEX_M33),y)
MULTIMEDIA_LIBS_DIR := components/aw/multimedia/lib_m33
SPEEX_LIBS_DIR := components/thirdparty/speex/libs/lib_m33
else ifeq ($(CONFIG_ARCH_RISCV),y)
MULTIMEDIA_LIBS_DIR := components/aw/multimedia/lib_riscv
SPEEX_LIBS_DIR := components/thirdparty/speex/libs/lib_riscv
else ifeq ($(CONFIG_ARCH_DSP),y)
MULTIMEDIA_LIBS_DIR := components/aw/multimedia/lib_dsp
SPEEX_LIBS_DIR := components/thirdparty/speex/libs/lib_dsp
endif
LDFLAGS-$(CONFIG_RTOPUS_TEST) += -L$(MULTIMEDIA_LIBS_DIR) -law_opuscodec
LDFLAGS-$(CONFIG_LIB_RECORDER) += -L$(MULTIMEDIA_LIBS_DIR) -lxrecorder -lstream -larecoder -lawrecorder -lmuxer -lrecord -law_amrenc -lcdx_base
ifeq ($(CONFIG_ARCH_SUN20IW2),y)
  LDFLAGS-$(CONFIG_LIB_RECORDER) += -L$(MULTIMEDIA_LIBS_DIR) -law_mp3enc
endif
#-law_oggdec
#LDFLAGS-$(CONFIG_RTPLAYER_TEST) += -L$(MULTIMEDIA_LIBS_DIR) -lrtplayer -lxplayer -lcdx_base -lplayback -lparser \
#			-lstream -ladecoder -law_aacdec -law_mp3dec -law_wavdec -law_opuscodec

#LDFLAGS-$(CONFIG_RTPLAYER_TEST) += -L$(MULTIMEDIA_LIBS_DIR) -lrtosplayer -law_aacdec -law_mp3dec -law_opuscodec  -law_wavdec -lrtosplayer

LDFLAGS-$(CONFIG_RTPLAYER_TEST) += -L$(MULTIMEDIA_LIBS_DIR) -lrtplayer -lxplayer -lplayback -lparser -lstream -lcdx_base -ladecoder -law_aacdec -law_mp3dec -law_opuscodec  -law_wavdec -ladecoder -law_flacdec -law_amrenc -law_amrdec -law_oggdec
ifeq ($(CONFIG_VIDEO_EARLY_RV_DECODE_SUPPORT), y)
  LDFLAGS-y += -L$(MULTIMEDIA_LIBS_DIR) -lcedarc -lm
endif
LDFLAGS-$(CONFIG_COMPONENT_SPEEX) += -L$(SPEEX_LIBS_DIR) -law_speex

ifeq ($(CONFIG_DRIVERS_VIN),y)
ifeq ($(CONFIG_ARCH_SUN55IW3),y)
LDFLAGS += -Ldrivers/rtos-hal/hal/source/vin/vin_isp/isp_server/out/isp601 -lisp_algo
else ifeq ($(CONFIG_ARCH_SUN300IW1),y)
LDFLAGS += -Ldrivers/rtos-hal/hal/source/vin/vin_isp/isp_server/out/isp603 -lisp_algo
endif
endif




ifeq ($(CONFIG_DRIVER_SUN300IW1_BT_CONTROLLER_BLE_ONLY), y)
  ifeq ($(CONFIG_BT_FW_LIB_LINK_V821B), y)
	LDFLAGS += -Ldrivers/drv/bluetooth/driver/controller/xradio/sun300iw1/ble_only/ -lxrblec_full_v821b
  else ifeq ($(CONFIG_BT_FW_LIB_LINK_V821WB2), y)
	LDFLAGS += -Ldrivers/drv/bluetooth/driver/controller/xradio/sun300iw1/ble_only/ -lxrblec_full_v821wb2
  endif
else ifeq ($(CONFIG_DRIVER_SUN300IW1_BT_CONTROLLER_BLINK_BLE_ONLY), y)
  ifeq ($(CONFIG_BT_FW_LIB_LINK_V821B), y)
	LDFLAGS += -Ldrivers/drv/bluetooth/driver/controller/xradio/sun300iw1/ble_only/ -lxrblec_blink_v821b
  else ifeq ($(CONFIG_BT_FW_LIB_LINK_V821WB2), y)
	LDFLAGS += -Ldrivers/drv/bluetooth/driver/controller/xradio/sun300iw1/ble_only/ -lxrblec_blink_v821wb2
  endif
endif

ifeq ($(CONFIG_DRIVERS_XRADIO),y)
  ifeq ($(CONFIG_WLAN_STA)_$(CONFIG_WLAN_AP), y_y)
    ifeq ($(CONFIG_WLAN_STA_WPS), y)
      LIB_WPA += -lxrwifi_wpas_wps_hostapd
    else
      LIB_WPA += -lxrwifi_wpas_hostapd
    endif
  else
    ifeq ($(CONFIG_WLAN_STA), y)
      ifeq ($(CONFIG_WLAN_STA_WPS), y)
        LIB_WPA += -lxrwifi_wpas_wps
      else
        LIB_WPA += -lxrwifi_wpas
      endif
    endif
    ifeq ($(CONFIG_WLAN_AP), y)
      LIB_WPA += -lxrwifi_hostapd
    endif
  endif

  ifeq ($(CONFIG_MUTIL_NET_STACK), y)
	ifeq ($(CONFIG_XRADIO_WLAN_PHY_LIB_LINK_V821WB2), y)
	  ifeq ($(CONFIG_STA_SOFTAP_COEXIST), y)
		LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821wb2/sta_ap_coex
      else
		LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821wb2
	  endif
    else ifeq ($(CONFIG_XRADIO_WLAN_PHY_LIB_LINK_V821B), y)
	  ifeq ($(CONFIG_STA_SOFTAP_COEXIST), y)
		LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821b/sta_ap_coex
	  else
		LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821b
	  endif
    else
	  ifeq ($(CONFIG_STA_SOFTAP_COEXIST), y)
		LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821/sta_ap_coex
	  else
		LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821
	  endif
    endif
	LDFLAGS += -lxrwifi_mac $(LIB_WPA) -lxrwifi_wireless_phy
  endif
endif

ifeq ($(CONFIG_DRIVERS_V821_USE_SIP_WIFI),y)
  ifeq ($(CONFIG_XRADIO_WLAN_PHY_LIB_LINK_V821WB2), y)
	LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821wb2 -lxrwifi_wireless_phy
  else ifeq ($(CONFIG_XRADIO_WLAN_PHY_LIB_LINK_V821B), y)
	LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821b -lxrwifi_wireless_phy
  else
	LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821 -lxrwifi_wireless_phy
ifeq ($(CONFIG_SMAC_ETF_MODE),y)
	LDFLAGS += -Ldrivers/drv/wireless/xradio/lib/sun300iw1/v821 -lxrwifi_etf_phy
endif
  endif
endif
