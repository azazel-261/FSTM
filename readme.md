# FSTM (Filesystem Time Machine)
###### Originally named File Time Machine but the abbreviation "FTM" is already a known tem soooooo

# THIS IS V2 README! TERRA REVIEWERS PLEASE REFER [HERE](https://github.com/azazel-261/FSTM/tree/v1.0) FOR THE V1 IF NEEDED

## What is this:

FSTM is a lightweight client-only (for now) VCS (Version Control System) written in C++

## Features (a.k.a. what currently works):

- Tracking files
- Blacklisting files, preventing them from being tracked
- Creating snapshots of the repository
- Traveling between snapshots, which will change your working directory to the state of the repository at the time of the snapshot
- Quickly reverting your working directory to the state of the last snapshot
- Creating timelines (the equivalent of git branches)
- Traveling between the timelines same as you would with snapshots
- Viewing your repository status as well as history on the current timeline
- Making your repository "Forget" a certain file! (WIP deleting it from history i couldn't finish that in time)

## Installation: 
### Pre-built (Windows/GNU Linux):
You can grab a build from the [releases page](https://github.com/azazel-261/FSTM/releases)
### Building from source:

###### Please make sure that openssl library is installed!

Firstly, clone the repository

`git clone https://github.com/azazel-261/FSTM && cd FSTM`

Initialize a cmake build

`cmake -S . -B build`

Lastly, switch to your build directory and build!

`cd build`

`cmake --build .`

If the build succeeds, the executable will be in the `build/src` directory 

## Usage:

I recommend adding your executable to PATH for easier access. You can use the `--help` flag to get a small help message from the executable

### Initialization:

To create a repository, run `fstm.exe init` in the desired folder

### Repository overview:

To get quick at-a-glance info about your repository, run `fstm.exe status`

This shows your current timeline, the first few letters of the current snapshot, as well as all the changes since the last snapshot

To get a history of your snapshots on the timeline, run `fstm.exe timeline history`. Pass an optional parameter `-d` (or `--depth`) to specify how long you want your history overview to be (depth defaults to 15 snapshots back)

### Tracking:

When a file is **tracked**, it will be present in the next snapshot (if it has been changed since the last snapshot)

To track a file, run `fstm.exe track path/to/file`

You can run `fstm.exe track *` to track all files in the repository or pass a folder to track all the files in that folder

Similarly, use `fstm.exe untrack path/to/file` (or `*`) to remove files from tracking

### Blacklisting:

When a file is **blacklisted**, it cannot be added to tracking via `fstm.exe track . . . `

To blacklist a file or a folder, simply run `fstm.exe blacklist path/to/file/or/folder`

Similarly, use `fstm.exe unblacklist path/to/file/or/folder` to remove a file or a folder from the blacklist

### Snapshots: 

Once you've made the desired changes and tracked all the affected files, it's time to snapshot!

Run `fstm.exe snapshot create` to create a snapshot of your repository. You can attach an optional parameter `-m` to add a message to your snapshot, like this:

`fstm.exe snapshot create -m "This is so cool!"`

Though the CLI tool provides no way to view snapshots, you can find those in the `.fstm/snapshots` folder in your repository

Each folder is named after the ID of the snapshot. You can view the message left by the snapshot owner in `example_snapshot_id1/.fstm/message.txt`, or browse through the files in this snapshot

To travel to a different snapshot, you can run `fstm.exe snapshot travel [id of the destination snapshot]`. Your workdir will then change to reflect the recorded state of the snapshot

### Timelines:

Much like a git branch, a timeline has one snapshot set as its latest, which the one that will be used to represent it

To create a new timeline, run `fstm.exe timeline create [desired name]`. A timeline will be created, with its latest automatically set to current snapshot

Any further snapshots will be automatically generated on top of the active timeline

Similarly to snapshots, simply use `fstm.exe timeline travel [desired name]` to travel to the snapshot set as current on the timeline

### Getting rid of things:

THESE CAN CAUSE YOU TO LOSE DATA, USE WITH CAUTION

You can use `fstm.exe return` to revert your workdir to the state of the current (checked out) snapshot

Recorded a wrong file? Run `fstm.exe forget path/to/file` to make the latest treat the specified file as deleted. If you forget to blacklist the file, it will reappear the next time you make a snapshot. Optional argument `-r` or `--recursive` will perform the operation on any previous snapshots that have info about the file

## Credits/Resources used:

- The [openssl library](https://openssl-library.org/) for creating the file hashes. Cmake says it's deprecated but i don't care, i'm not using it for anything cybersecurity-related anyways
- The awesome (!) [CLI11 library](https://github.com/CLIUtils/CLI11) for parsing the command line arguments. I probably would've spent another 15 hours to figure that out on my own
- [cppreference.com](https://cppreference.com/) for their amazing documentation 