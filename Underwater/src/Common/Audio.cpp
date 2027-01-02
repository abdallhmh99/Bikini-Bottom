#include "Common/Audio.h"
#include <mmsystem.h>
#include <dsound.h>
#include <cstring>

// لكل صوت مخزن مستقل حتى يعمل مع الموسيقى في اللحظة نفسها.
struct Sound {
    const char* name;
    IDirectSoundBuffer* buffer = nullptr;
    float level = 0;
};

static IDirectSound* device = nullptr;
static Sound music{"MUSIC"}, rocket{"ROCKET"};
static Sound* sounds[] = {&music,&rocket};
static bool muted = false;
static float launchTime = 0;
static constexpr DWORD rate = 32000;

// جميع الملفات المضمّنة WAV بصيغة PCM وستيريو 16 بت وترويسة من 44 بايت.
static void load(Sound& sound) {
    HRSRC id = FindResourceA(nullptr,sound.name,MAKEINTRESOURCEA(10));
    if (!id) return;
    DWORD size = SizeofResource(nullptr,id);
    auto data = static_cast<const char*>(LockResource(LoadResource(nullptr,id)));
    if (!data || size<=44 || memcmp(data+36,"data",4)!=0) return;

    WAVEFORMATEX format = {WAVE_FORMAT_PCM,2,rate,rate*4,4,16,0};
    DSBUFFERDESC desc = {};
    desc.dwSize = sizeof(desc);
    desc.dwBufferBytes = size-44;
    desc.dwFlags = DSBCAPS_CTRLVOLUME;
    desc.lpwfxFormat = &format;
    IDirectSoundBuffer* buffer = nullptr;
    if (FAILED(device->CreateSoundBuffer(&desc,&buffer,nullptr))) return;
    void* samples = nullptr;
    DWORD bytes = 0;
    if (FAILED(buffer->Lock(0,size-44,&samples,&bytes,nullptr,nullptr,0))) {
        buffer->Release();
        return;
    }
    memcpy(samples,data+44,bytes);
    buffer->Unlock(samples,bytes,nullptr,0);
    sound.buffer = buffer;
    buffer->SetVolume(DSBVOLUME_MIN);
    if (&sound==&music) buffer->Play(0,0,DSBPLAY_LOOPING);
}

void startAudio(HWND window) {
    // عند غياب جهاز صوت تستمر المدينة بالعمل.
    if (FAILED(DirectSoundCreate(nullptr,&device,nullptr))) return;
    if (FAILED(device->SetCooperativeLevel(window,DSSCL_NORMAL))) return;
    for (Sound* sound : sounds) load(*sound);
}

void stopAudio() {
    for (Sound* sound : sounds) {
        if (sound->buffer) sound->buffer->Release();
        sound->buffer = nullptr;
    }
    if (device) device->Release();
    device = nullptr;
}

void toggleAudio() {
    muted = !muted;
    if (muted) {
        for (Sound* sound : sounds)
            if (sound->buffer) sound->buffer->SetVolume(DSBVOLUME_MIN);
    }
}

void rocketSound() {
    if (!rocket.buffer || muted) return;
    launchTime = 4;
    rocket.buffer->SetCurrentPosition(0);
    rocket.buffer->SetVolume(0);
    rocket.buffer->Play(0,0,0);
}

void updateAudio(float dt) {
    launchTime = std::max(0.f,launchTime-dt);
    if (muted || !music.buffer) return;

    // تخفت الموسيقى لأربع ثوانٍ عند الإطلاق ثم تعود تدريجياً.
    float target = launchTime > 0 ? .31f * .28f : .31f;
    music.level += (target-music.level)*std::min(1.f,dt*6);
    // يقيس DirectSound المستوى بأجزاء من مئة من الديسيبل.
    long volume = music.level<.001f ? DSBVOLUME_MIN : long(2000*log10f(music.level));
    music.buffer->SetVolume(volume);
}
