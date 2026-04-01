# libserver

Suite of various C libraries I developed to use on my server emulator projects. These are general purpose, so feel free to grab anything if you find it useful.

Delivered as is, I won't accept requests.

## Libraries

- **libsocket**: Sockets management library.
- **libhttp**: libsocket HTTP extension library.
- **libthread**: Worker thread management library.
- **libvector**: Dynamic vectors library.
- **libdb**: Database management library (LMDB wrapper).
- **libini**: INI file parser library (based on rxi/ini).

## Changelog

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