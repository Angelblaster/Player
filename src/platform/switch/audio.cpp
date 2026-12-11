/*
 * This file is part of EasyRPG Player.
 *
 * EasyRPG Player is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * EasyRPG Player is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with EasyRPG Player. If not, see <http://www.gnu.org/licenses/>.
 */

#ifdef SUPPORT_AUDIO

#include "audio.h"
#include "output.h"

#include <switch.h>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <malloc.h>

#define ALIGN_TO(x, a) (((x) + ((a) - 1)) & ~((a) - 1))

namespace {
	const int samplerate = 48000;
	const int bytes_per_sample = 4;
	const int samples_per_buf = 4096;
	const int buf_size = samples_per_buf * bytes_per_sample;
	// Upper bound for waiting on a released buffer.
	// The system suspends the audio output while the application is in the
	// background (e.g. when it is closed through the HOME menu). No buffer is
	// released in that state and waiting forever prevents the thread from
	// noticing the termination request, which blocks the whole shutdown.
	const u64 wait_timeout_ns = 100000000ULL; // 100 ms
	const s64 error_sleep_ns = 10000000LL; // 10 ms
	NxAudio* instance = nullptr;
	uint8_t* audio_buffers[2] = { nullptr, nullptr };
	bool thread_started = false;
}

void switch_audio_thread(void*) {
	AudioOutBuffer source_buffers[2];

	// Init audio buffers
	for (int i = 0; i < 2; i++){
		source_buffers[i].next = NULL;
		source_buffers[i].buffer = audio_buffers[i];
		source_buffers[i].buffer_size = buf_size;
		source_buffers[i].data_size = buf_size;
		source_buffers[i].data_offset = 0;
		instance->LockMutex();
		instance->Decode((uint8_t*)source_buffers[i].buffer, buf_size);
		instance->UnlockMutex();
		audoutAppendAudioOutBuffer(&source_buffers[i]);
	}

	while (!instance->termStream) {
		AudioOutBuffer* released_buffer = NULL;
		uint32_t released_count = 0;

		Result rc = audoutWaitPlayFinish(&released_buffer, &released_count, wait_timeout_ns);
		if (R_FAILED(rc) || released_count == 0 || released_buffer == NULL) {
			// Timeout (output suspended) or nothing released: Check the
			// termination flag again instead of using an invalid buffer
			if (R_FAILED(rc) && R_DESCRIPTION(rc) != KernelError_TimedOut) {
				svcSleepThread(error_sleep_ns);
			}
			continue;
		}

		instance->LockMutex();
		instance->Decode((uint8_t*)released_buffer->buffer, buf_size);
		instance->UnlockMutex();
		audoutAppendAudioOutBuffer(released_buffer);
	}
}

NxAudio::NxAudio(const Game_ConfigAudio& cfg) :
	GenericAudio(cfg)
{
	instance = this;

	audoutInitialize();
	audoutStartAudioOut();

	mutexInit(&audio_mutex);

	SetFormat(samplerate, AudioDecoder::Format::S16, 2);

	for (int i = 0; i < 2; i++) {
		audio_buffers[i] = (uint8_t*)memalign(0x1000, ALIGN_TO(buf_size, 0x1000));
		if (audio_buffers[i]) {
			memset(audio_buffers[i], 0, ALIGN_TO(buf_size, 0x1000));
		}
	}

	if (!audio_buffers[0] || !audio_buffers[1]) {
		Output::Debug("Failed to allocate audio buffers.");
		return;
	}

	if (R_FAILED(threadCreate(&audio_thread, switch_audio_thread, NULL, NULL, 0x10000, 0x2B, -2))) {
		Output::Debug("Failed to init audio thread.");
		return;
	}

	if (R_FAILED(threadStart(&audio_thread))) {
		threadClose(&audio_thread);
		Output::Debug("Failed to init audio thread.");
		return;
	}

	thread_started = true;
}

NxAudio::~NxAudio() {
	if (thread_started) {
		// Closing streaming thread (returns after wait_timeout_ns at the latest)
		termStream = true;
		threadWaitForExit(&audio_thread);

		// Deleting thread
		threadClose(&audio_thread);
		thread_started = false;
	}

	// Terminating audio API
	audoutStopAudioOut();
	audoutExit();

	// The buffers are released after the output was stopped because they
	// are still queued while the output is running
	for (int i = 0; i < 2; i++) {
		free(audio_buffers[i]);
		audio_buffers[i] = nullptr;
	}

	termStream = false;
	instance = nullptr;
}

void NxAudio::LockMutex() const {
	mutexLock((Mutex*)&audio_mutex);
}

void NxAudio::UnlockMutex() const {
	mutexUnlock((Mutex*)&audio_mutex);
}

#endif
