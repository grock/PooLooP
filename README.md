# IMPORTANT NOTE
The setup of the repository is not complete yet, so that the compilation and/or application may not work as expected.
As it is the first C++ project that has come to the point where it leaves the development directory, I just found out that resources either need to be embedded in the executable, or stay beside it.
Which means that this part must be implemented, or else anyone downloading the project would need to manually copy the directory structure alongside the compiled executable.
The changes will be made as soon as possible and commited here once ready.

# Description

PooLooP is a loop application that connects to JACK.

It allows for recording samples that will then be looped infinitely to create a backing track for musical improvisation.


# Quickstart

1. Configure and start JACK for your instruments.
2. Open PooLooP.
3. Go to the file menu and press "Connect to JACK".
4. In the JACK connections window, connect the appropriate inputs and outputs according to your setup.
5. Back in PooLooP, press the "Play" button to start the playback.
6. Press the "Record" button to record a new sample.
	The recording will start on the next beat 1 and will last for "Beat to record" beats.
7. Repeat step 6 until your backing track is completed.
8. Improvise.


# Manual

## Menus
- **File**
  - **Connect to JACK**: Connects the application to a running JACK server.
  - **Disconnect from JACK**: Disconnects the application from a running JACK server.
- **Help**
  - **About**: Displays a basic description of the application and its version number.

## Left column - Playback management
- **Play button**: Start the playback.
  - The sounds coming from the connected instrument(s) will be played through the output(s) connected.
  - Recorded samples will be played in loop.
  - Playback must be active in order to hear sounds coming from instruments and to activate the recording of samples.
- **Beats per measure number picker**: Defines how many beats are present in a single measure.
- **Beats per minute number picker**: Defines the beats per minute (BPM) of the song.
- **Metronome check box**: When checked, a metronome click will be heard on each beat.
- **Beat number**: The beat count of the measure.
  - When the "Record" button is pressed, recording will only start when this value changes to 1.
- **Beat progress bar**: The progress of the current.
  - When at 0, the beat just started, when at 100%, the next beat starts.
- **Beat visual indicator**: A green circle is shown on each beat.
  - It is similar to the metronome click, but in a visual fashion rather than audio.

## Middle column - Samples
- **Sample list**: All recorded samples are listed here.
  - Each sample can be given a name, each sample will also be appended a unique number to prevent name collisions.

## Right column - Recording management
- **Record button**: Starts the recording.
  - Playback must be activated from recording to be allowed.
  - Recording will always start on the next beat 1.
  - Once a sample is recorded, it will appear in the sample list and will be automatically played in loop.
- **Beats to record number picker**: Defines how many beats the recording will last.
- **Sample name text box**: The next sample that is recorded will have the name written here.
  - This name will be visible in the sample list, appended with a unique number to prevent name collisions.
  - It is possible to personalize the name of each sample, or to keep the same name for every sample.
- **Delete sample button**: Deletes the sample that is currently selected in the sample list.
  - Once a sample is deleted, it is completely lost. It is removed from the sample list, its audio will be removed from the playback and its connections in JACK will also be removed.
- **Delete all samples button**: Deletes all the samples that have been recorded in the current session.
  - Just like in the deletion of a single sample, all information about all samples will be removed.

## Bottom - Logging
- **Logging text box**: Most events that happen within the application will be logged here.

## Status bar
- The current state of the connection to JACK is written here.


# Dependencies

- [wxWidgets](https://wxwidgets.org)
- [JACK](https://jackaudio.org)


# Compilation

Run the script "compile.sh".

```
$ ./compile.sh
```
