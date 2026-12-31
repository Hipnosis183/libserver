# libserver

Suite of various C libraries I developed to use on my server emulator projects. These are general purpose, so feel free to grab anything if you find it useful.

Delivered as is, I won't accept requests.

## Libraries

- **libdb**: Database management library (LMDB wrapper).
- **libhttp**: libsocket HTTP extension library.
- **libini**: INI file parser library (based on rxi/ini).
- **libschedule**: Scheduled events library.
- **libsocket**: Sockets management library.
- **libthread**: Worker thread management library.
- **libvector**: Dynamic vectors library.

## Changelog

### 2026/12/30

- **libschedule** - 1.0
  - Initial release

- **libsocket** - 1.3
  - Added `keep` parameter to connections, prevents freeing the connection memory after `LS_EVENT_CLOSE`
    - Enabled by setting `connection->keep` to a non-zero value, requires to free the connection manually

- **libthread** - 1.1
  - Fixed tasks queue resizing when full
    - Prevents overwriting pending tasks

- **libvector** - 1.1
  - Fixed elements shifting in `lv_insert`
    - Prevents out of bounds memory access

### 2026/04/01

- **libsocket** - 1.2
  - Added timer support, fires `LS_EVENT_TIMER` every time a given interval passes
    - Enabled by setting `connection->timer.interval` to a non-zero value in milliseconds inside `LS_EVENT_ACCEPT`

### 2025/10/01

- **libhttp** - 1.0
  - Initial release

- **libdb** - 1.1
  - Updated `flags` parameter in `ld_init`
    - Changed from `uint*` to `uint`, use `0` instead of `NULL`
  - Fixed memory allocation of `ld_data` structures
    - Prevents potential memory errors at runtime if data is too large

- **libsocket** - 1.1
  - Added `userdata` parameter in `ls_listen`
    - Updated to support `libhttp` internal handler function

### 2025/09/12

- **libdb** - 1.0
  - Initial release

- **libini** - 1.0
  - Initial release

- **libsocket** - 1.0
  - Initial release

- **libthread** - 1.0
  - Initial release

- **libvector** - 1.0
  - Initial release