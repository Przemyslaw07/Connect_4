# Contributing to Connect 4
Thank you for your interest in contributing to Connect_4! We appreciate your time and effort in helping to improve our project. Before you get started, please take a moment to review these guidelines.
## Project Setup
### Clone instructions
1. Clone the repository: `git clone https://github.com/Przemyslaw07/Connect_4.git`
2. Navigate to the project directory: `cd Connect_4`
### Debug build instructions
* `cmake --workflow debug` - Generates the build environment and builds the project.  
* `cmake --build --preset debug-build` - Builds on an existing environment.  
* `cmake --build --preset debug-clean-build` - Does a clean rebuild.
## Commit Message Guidelines
### Commit title
`[<your-username>] <commit-summary>`
### Commit content
`[<tag>] <change>`
#### Tags example
* [Added]
* [Removed]
* [Fixed]
* [Changed]
### Example
```
[Przemyslaw07] Bots update

[Added] New bot (hard)
[Fixed] Easy bot column selection
```
### Sign‑off (required)  
All commits **must** include a valid DCO sign‑off.  
This certifies that you have the right to submit the code and agree to license it under GPL‑3.0.  
Use the `-s` flag when committing:  
`git commit -s -m "[Przemyslaw07] Bots update"`  
## Pull Request Message Guidelines
### Pull Request title
`[<your-username>] <pull-request-summary>`
### Pull Request content
```
Description
<pull-request-description>
Changes made
<commit-title>
<commit-content>
<commit-files-changed>
```
### Example (code)
```
# Description
added a new bot (hard) and fixed bugs
# Changes made
## [[Przemyslaw07] Bots fixes](link to a specific commit)
* **[Fixed]** Hard bot column selection
* **[Fixed]** Hard bot description
> **Files affected:** player.cpp, player.hpp
## [[Przemyslaw07] Bots update](link to a specific commit)
* **[Added]** New bot (hard)
* **[Fixed]** Easy bot column selection
> **Files affected:** player.cpp, player.hpp
```
## Licensing and Contributor Agreement
By contributing, you agree that:
* Your contributions are licensed under the same license as the project (GPL‑3.0)
* You certify that you wrote the code or have the right to submit it
* All commits must include a valid DCO sign‑off
* Contributions become part of a public open‑source project

