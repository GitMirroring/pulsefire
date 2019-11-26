/*
 * Copyright (c) 2011, Willem Cazander
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification, are permitted provided
 * that the following conditions are met:
 * 
 * * Redistributions of source code must retain the above copyright notice, this list of conditions and the
 *   following disclaimer.
 * * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and
 *   the following disclaimer in the documentation and/or other materials provided with the distribution.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL
 * THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT
 * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
 * TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */



#include "sys.h"

void Sys_time_int(void) {
	uint8_t time_tick = pf_data.sys_time_ticks;
	time_tick++;
	if (time_tick >= (F_CPU/8/256/100)) { // 78 fits in 8bit on avr8
		time_tick = ZERO;
		
		uint8_t time_csec = pf_data.sys_time_csec;
		time_csec++;
		if (time_csec >= 100) {
			time_csec = ZERO;
		}
		pf_data.sys_time_csec = time_csec;
		
		// devide time to 20hz and provide single shot time pulse
		uint8_t time_loop = pf_data.sys_loop_time;
		time_loop++;
		if (time_loop >= 5) {
			time_loop = ZERO;
		
			uint8_t time_idx = pf_data.sys_loop_time_idx;
			time_idx++;
			if (time_idx >= 20) {
				time_idx = ZERO;
			}
			pf_data.sys_loop_time_idx = time_idx;
			pf_data.sys_loop_run = time_idx;
		}
		pf_data.sys_loop_time = time_loop;
	}
	pf_data.sys_time_ticks = time_tick;
}

void Sys_do_int(uint8_t pin_int) {

	uint8_t mode = ZERO;
	if (pin_int==ZERO) {
		pf_data.int_0freq_cnt++;
		mode = pf_conf.int_0mode;
	} else {
		pf_data.int_1freq_cnt++;
		mode = pf_conf.int_1mode;
	}
	if (mode == INT_MODE_PULSE_FIRE) {
#ifdef SF_ENABLE_PWM
		PWM_pulsefire();
		//if (pf_conf.avr_pin2_map == PIN2_FIRE_IN && pf_data.pulse_fire == ZERO) {
		//	Vars_setValueInt(Vars_getIndexFromPtr((CHIP_PTR_TYPE*)&pf_data.pulse_fire),ZERO,ZERO,ONE);
		//	return;
#endif
	} else if (mode == INT_MODE_PULSE_HOLD) {
#ifdef SF_ENABLE_PWM
	if (pf_data.pulse_hold_fire == ZERO) {
		Vars_setValueInt(Vars_getIndexFromPtr((CHIP_PTR_TYPE*)&pf_data.pulse_hold_fire),ZERO,ZERO,ONE);
		return;
	}
#endif
	} else if (mode == INT_MODE_MAP) {
		for (uint8_t i=ZERO;i < INT_MAP_MAX;i++) {
			uint16_t v = pf_conf.int_map[i][QMAP_VAR];
			if (v==QMAP_VAR_NONE) {
				continue;
			}
			uint16_t value = ZERO;
			if (pin_int==ZERO) {
				value = pf_conf.int_map[i][QMAP_VALUE_A];
			} else {
				value = pf_conf.int_map[i][QMAP_VALUE_B];
			}
			if (value==ZERO) {
				continue;
			}
			uint16_t vIdx = pf_conf.int_map[i][QMAP_VAR_IDX];
			Vars_setValueInt(v,vIdx,ZERO,value);
		}
	}
}

void Sys_loop(void) {
	// Update uptime
	pf_data.sys_uptime++;

	// Update main loop speed
	if (pf_data.sys_loop_cnt > 0) {
		pf_data.sys_speed = pf_data.sys_loop_cnt;
	}
	pf_data.sys_loop_cnt = ONE;

#ifdef SF_ENABLE_PWM
	// also update pulse_fire_freq here when is different
	if (pf_data.pulse_fire_freq_cnt != pf_data.pulse_fire_freq) {
		Vars_setValue(Vars_getIndexFromPtr((CHIP_PTR_TYPE*)&pf_data.pulse_fire_freq_cnt),ZERO,ZERO,pf_data.pulse_fire_freq_cnt);
	}
	pf_data.pulse_fire_freq_cnt = ZERO;
#endif

	if (pf_data.int_0freq_cnt != pf_data.int_0freq) {
		Vars_setValue(Vars_getIndexFromPtr((CHIP_PTR_TYPE*)&pf_data.int_0freq_cnt),ZERO,ZERO,pf_data.int_0freq_cnt);
	}
	if (pf_data.int_1freq_cnt != pf_data.int_1freq) {
		Vars_setValue(Vars_getIndexFromPtr((CHIP_PTR_TYPE*)&pf_data.int_1freq_cnt),ZERO,ZERO,pf_data.int_1freq_cnt);
	}

	pf_data.int_0freq_cnt = ZERO;
	pf_data.int_1freq_cnt = ZERO;
}

