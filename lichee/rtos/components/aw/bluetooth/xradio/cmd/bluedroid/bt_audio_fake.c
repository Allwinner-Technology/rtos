/* SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */


//#ifndef CONFIG_COMPONENTS_AW_ALSA_LIB
#ifndef CONFIG_COMPONENTS_AW_TINY_ALSA_LIB

#include "aw-alsa-lib/pcm.h"

int snd_pcm_open(snd_pcm_t **pcm, const char *name,
		snd_pcm_stream_t stream, int mode)
{
	return -1;
}

int snd_pcm_close(snd_pcm_t *pcm)
{
	return -1;
}

int set_param(snd_pcm_t *handle, snd_pcm_format_t format,
			unsigned int rate, unsigned int channels,
			snd_pcm_uframes_t period_size,
			snd_pcm_uframes_t buffer_size)
{
	return -1;
}

ssize_t snd_pcm_frames_to_bytes(snd_pcm_t *pcm, snd_pcm_sframes_t frames)
{
	return -1;
}

snd_pcm_sframes_t snd_pcm_bytes_to_frames(snd_pcm_t *pcm, ssize_t bytes)
{
	return -1;
}

snd_pcm_sframes_t snd_pcm_writei(snd_pcm_t *pcm, const void *buffer, snd_pcm_uframes_t size)
{
	return -1;	
}

snd_pcm_sframes_t snd_pcm_readi(snd_pcm_t *pcm, void *buffer, snd_pcm_uframes_t size)
{
	return -1;
}

void xrun(snd_pcm_t *handle)
{
}

void __libc_fini_array(void)
{
}

int console_write(const void *buf, size_t len, void *privata_data)
{
	return -1;
}
#endif
