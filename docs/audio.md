# Beckett Reference

## Audio class
The `Audio` class wraps around the SoLoud library.

### Methods

#### `Initialize()`
Static method. Initializes SoLoud.

#### `Update(float dt)`
Static method. Called every time down the game loop. Updates SoLoud, then goes through any pending volume changes.

#### `SetListenerPosition(vec3 pos)`
**UNTESTED**

### Members

#### `bool Enabled`
Is audio enabled in general? Assumes true. If FMOD fails to initialize for any reason, this is set to false. Loading and playing sounds only works if it's true.

#### `float MusicVolume`
Background music volume, where `1.0` is full blast. *Volume members may be removed in a redesign.*

#### `float AmbientVolume`
Ambient noise volume.

#### `float SoundVolume`
General sounds volume.

#### `float SpeechVolume`
Dialogue volume.

## AudioSoundBase class

### Methods

#### `Play(bool force = false, bool* whoCares = nullptr, bool in3D = true)`
Plays the sound. If it's already playing, it won't restart or anything *unless* `force` is true. If `whoCares` is set, that bool will be `true` until the sound finishes playing.

#### `IsPlaying()`
Returns true if the sound is currently playing.

#### `Pause()`
Pauses the sound. Calling `Play` afterwards will resume playback.

#### `Stop()`
Stops playing the sound. Calling `Play` afterwards will restart playback.

#### `UpdateVolume()`
Mostly for internal use but you never know. Updates both the `Volume` member and the wrapped FMOD channel's volume.

#### `SetPitch(float ratio)`
Changes the pitch of the sound. Works best if it's not already playing. `ratio` is a percentage where `1.0` is the original and `2.0` is double that. For convenience.

#### `SetPosition(vec3 pos`
**UNTESTED**

#### `SetPan(float pos)`
Sets the sound's position in 2D stereo space where `-1.0` is fully to the left and `1.0` is fully to the right.

#### `SetLoop(true)`
Does nothing for an `AudioSoundBase`.

#### `RegisterListener(AudioEventLister* listener)`
Registers an AudioEventListener to receive messages for audio with timed events.

#### `UnregisterListener(AudioEventListener* listener)`
Unregisters an AudioEventListener.

### Members

#### `float Volume`
Volume for this sound specifically, where again `1.0` is full blast.

## Sound class
As a subclass of `AudioSoundBase`, this inherits all the above.

### Methods

#### `Sound(string filename, SoundType type)`
Constructor. Loads a sound file for later use. If it's an Ogg Vorbis file it's allowed to loop using the `LOOP_START` tag, specified in samples. *`type` may be removed later in a redesign.*

## Stream class
As a subclass of `AudioSoundBase`, this inherits all the above.

### Methods

#### `Stream(string filename, SoundType type)`
Constructor. Loads a sound file for later use. If it's an Ogg Vorbis file it's allowed to loop using the `LOOP_START` tag, specified in samples. *`type` may be removed later in a redesign.*

The only difference between a `Sound` and a `Stream` is that one wraps a SoLoud `Wav` and the other a `WavStream`. Wow.

