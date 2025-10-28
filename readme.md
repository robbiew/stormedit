# Storm Edit

A Free Opensource QUICK BBS style external editor for Linux BBSes.

Build:

```
git submodule init
git submodule update
cmake .
make
```

Usage:

```
stormedit -m /path/to/msgtmp -i /path/to/msginf -d /path/to/door.sys
```

 * **-m** the full path and filename of the MSGTMP file the bbs will create with quote lines and read back in with message information
 * **-i** the full path and filename of the MSGINF file the bbs creates with info on the message
   * Line 1: From Name
   * Line 2: To Name
   * Line 3: Subject
   * Line 4 - 6: Unused
 * **-d** the full path and filename of the dropfile (door.sys or door32.sys)
 * **-l** local mode (used without **-d**)
 * **-s** socket handle (optional)
 
Ensure stormedit is run from it's working directory so it can find it's backdrop ansi file.
