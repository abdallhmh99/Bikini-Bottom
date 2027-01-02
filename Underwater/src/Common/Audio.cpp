#include "Common/Audio.h"
#include "Vehicles/BoatCar.h"
#include "Vehicles/Submarine.h"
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
static Sound music{"MUSIC"}, rocket{"ROCKET"}, engine{"ENGINE"};
static Sound reef{"REEF"}, diner{"DINER"}, park{"PARK"}, harbor{"HARBOR"};
static Sound* sounds[] = {&music,&rocket,&engine,&reef,&diner,&park,&harbor};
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
    if (&sound==&engine) desc.dwFlags |= DSBCAPS_CTRLFREQUENCY;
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
    if (&sound!=&rocket) buffer->Play(0,0,DSBPLAY_LOOPING);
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

// الانتقال التدريجي بين المناطق يمنع انقطاع الصوت فجأة.
static void fade(Sound& sound,float target,float dt) {
    if (!sound.buffer) return;
    sound.level += (target-sound.level)*std::min(1.f,dt*6);
    // يقيس DirectSound المستوى بأجزاء من مئة من الديسيبل.
    long volume = sound.level<.001f ? DSBVOLUME_MIN : long(2000*log10f(sound.level));
    sound.buffer->SetVolume(volume);
}

// نرفع نبرة المحرك وصوته مع السرعة، حتى عند الرجوع للخلف.
static void updateEngine(float gain,float dt) {
    float speed = sub.speed;
    if (driver >= 0) speed = fabsf(cars[driver].speed);
    float ratio = speed / boatSpeed;
    if (engine.buffer) engine.buffer->SetFrequency(DWORD(rate*(.83f+.61f*ratio)));

    float volume = 0;
    if (driver >= 0 || sub.aboard) volume = (.26f+.29f*ratio)*gain;
    fade(engine,volume,dt);
}

// يبدأ الصوت بالتلاشي في آخر خمس وحدات قبل حدود المنطقة.
static float areaVolume(float dx, float dz, float radius) {
    float distance = hypotf(dx,dz);
    return std::clamp((radius-distance)/5, 0.f, 1.f);
}

static void updateAreaSounds(const Camera& camera, float gain, float dt) {
    // في المناظر المرتفعة نعتمد موضع المنطقة أمام الكاميرا.
    float reach = std::clamp((camera.y-2)*2, 0.f, 20.f);
    float angle = camera.yaw*pi/180;
    float x = camera.x + reach*sinf(angle);
    float z = camera.z - reach*cosf(angle);

    // خارج مجال السمع نخفّض الصوت تدريجياً حتى الصفر.
    if (camera.y < -1 || camera.y > 14) gain = 0;
    fade(reef,   .55f * gain * areaVolume(x+31, z-6, 17), dt);
    fade(diner,  .45f * gain * areaVolume(x, z+17, 12), dt);
    fade(park,   .36f * gain * areaVolume(x-27, z+4, 18), dt);
    fade(harbor, .54f * gain * areaVolume(x-1, z-10, 14), dt);
}

void updateAudio(const Camera& camera,float dt) {
    launchTime = std::max(0.f,launchTime-dt);
    if (muted || !device) return;

    // نخفّض بقية الأصوات مؤقتاً لإبراز الإطلاق.
    float gain = launchTime > 0 ? .28f : 1.f;
    fade(music,.31f*gain,dt);
    updateAreaSounds(camera,gain,dt);
    updateEngine(gain,dt);
}
