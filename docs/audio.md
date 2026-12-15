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
```cpp
Sound wow{ "wow.ogg" };
bool waitingForWow { false };

wow.Play(false, &waitingForWow);
//waitingForWow will be set to false when it's done.
```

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
```cpp
Stream wow{ "cantina.ogg" };
cantina.Play();
cantina.SetPitch(0.75f);
//Play at 75% speed
```

#### `SetPosition(vec3 pos)`
**UNTESTED**

#### `SetPan(float pos)`
Sets the sound's position in 2D stereo space where `-1.0` is fully to the left and `1.0` is fully to the right.

#### `SetLoop(bool loop)`
Does nothing for an `AudioSoundBase`, but otherwise toggles looping for a sound.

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
Constructor. Loads a sound file for later use. If it's an Ogg Vorbis file it's allowed to loop using the `LOOP_START` tag, specified in samples. If there's no such tag, it won't loop *by default*.

**`type` may be removed later in a redesign.**

## Stream class
As a subclass of `AudioSoundBase`, this inherits all the above.

### Methods

#### `Stream(string filename, SoundType type)`
Constructor. Loads a sound file for later use. If it's an Ogg Vorbis file it's allowed to loop using the `LOOP_START` tag, specified in samples. If there's no such tag, it won't loop *by default*. 

**`type` may be removed later in a redesign.**

### Members

#### Name
The name of the song, assuming this is set in the Ogg Vorbis file.

#### Artist
The name of the artist, assuming this is set in the Ogg Vorbis file.

The only differences between a `Sound` and a `Stream` is that one wraps a SoLoud `Wav` and the other a `WavStream`, and `Stream` cares about the artist and title fields. Wow.

## AudioEventListener class
`AudioEventListener` can be combined with other classes to allow anything to react to predetermined events in a sound or stream.

When a sound or stream is loaded and a matching `.txt` file is available, that file should contain a list of timestamps and text that you can create and export with the Labels feature in ~~Audacity~~ Tenacity:
```text
13.390125	13.390125	I hate a moral coward, one who lacks a manly spark
17.057834	17.057834	I just detest a man afraid to go home in the dark
20.715575	20.715575	I always spend my evenings where there's women wine and song
24.443083	24.443083	But like a man I always bring my little wife along
```
The first column is the starting time. The second column is the ending time, which is the same for "point" tags, and is entirely ignored for now to simplify things a bit.

![Tenacity showing the first thirty or so seconds of "I'm a Member of the Midnight Crew" by Eddie Morton, with the lyrics underneath.](labels.png)

### Methods

#### `AudioEvent(float time, string& text)`
`time` will be the time in seconds at which the event was triggered from the start of the sound or stream. `text` will be the event's tag.

