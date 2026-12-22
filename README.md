Woker 

An Arduino-based alarm clock with integrated weather metrics. 

## Architecture 

## Getting Started 

- Clone the repo : 
```bash 
git clone # TODO : Add link here
```

- Create Platformio project: 
```bash 
# Create basic architecture 
pio project init --board uno
# Add compile_commands.json fir Neovim integration 
pio run -t compiledb
```

- Build & Upload project: 
```bash 
# Build only 
pio run

# Build & upload 
pio run -t upload

# Open serial monitor
pio device monitor
```
