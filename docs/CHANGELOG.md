# CHANGELOG

## C-Menu-0.2.9

*2026-12-09T18:40:03-06:00* - FIXES: #1103 in lf, there was a problem in the after and before date options. That has been fixed and tested. The full date time format conforms to the ISO 8601 standard, which is YYYY-MM-DDTHH:MM:SS. To make the date options more user friendly. Only the date may be specified in (YY-MM-DD) format, and the time will default to 00:00:00. Only the time may be specified in (HH:MM:SS) format, and the current date (in local time) will be used. NOTE: Over the past few months, C-Menu has been massively re-factored to accommodate pluggable user interfaces like NCurses, Notcurses, and SDL. The core logic of lf has been re-engineered to use an atomic lock-free ring buffer with spin locks and arena memory allocation, which has greatly improved performance and stability. That resulted in the recent outcropping of bugs, which has and will continue to be aggressively addressed. Not only is the codebase more maintainable and easier to work with, it can scale. 

*2026-12-09T13:17:27-06:00* - DOCUMENTATION UPDATES 

*2026-12-09T12:39:56-06:00* - FIX: The last commit included lf_fast.h, which was not intended. It should have been lf.h. That has been corrected in this commit. 

*2026-12-09T12:29:34-06:00* - UPGRADE: Added an option "-F fast output" which tells lf the receiver can take high speed input. For example, /usr/bin/wc will take input from lf at a high speed. Otherwise output will be governed if output is a pipe or socket. If you are using a slow terminal, use -FN option. 

*2026-12-08T21:09:55-06:00* - FIXES: lf was not sorting the files correctly due to a flag not being set in the proper place. This commit fixes that issue and ensures that the files are sorted correctly. 

*2026-12-08T18:40:55-06:00* - FIXES: There was an issue when using piped output of lf to connect to View's standard input. We had been using /usr/bin/wc to test piped output from lf and it had no problems. However View is a much more complicated program, and lf is so fast that it overran View's input buffer resulting in corruption. View was also working fine with output to file because the kernel guarantees write() to a file is atomic, but it does not guarantee that for pipes. The solution was to guard lf's output buffer with an atomic futex. To add another layer of control, we also modified View to use polling to read from its input buffer, which allows it to handle bursts of data more gracefully. We have been testing huge directories with hundreds of thousands of files and have not seen any corruption since these changes were made. We also changed the way lf allocates threads. We still allow the user to specify the number of threads, but for automatic detection, we reserve 25% or 35% of the available CPU cores for sort, depending on whether the user has specified color or not. This is because sorting is a CPU-intensive operation, and we want to ensure that there are enough resources available for other tasks. We also made some performance improvements to the sorting algorithm itself, which has resulted in faster sorting times for large directories. Overall, these changes have made lf more robust and reliable when working with large directories and piped output. 

*2026-12-07T18:38:12-06:00* - FIXES AND UPDATES: Modified lf's default thread allocation to reserve 20% of the threads for other processes. The user can still specify the number of threads to use, but the default behavior will now be more considerate of other processes running on the system. We will probably make this a configurable option in the future. 

*2026-12-06T13:39:59-06:00* - FIXES and DOCUMENTATION UPDATES - further refined lf's dircolor processing to comply with GNU coreutils dircolors(1) and added a new screenshot for the same. 

*2026-12-04T23:16:06-06:00* - FIXES: lf had a segfault caused by inadvertently deleted code. That code has been restored, and dircolors support has been updated to handle more edge cases while improving performance. 

*2026-12-03T21:36:20-06:00* - FEATURE UPGRADE: Added color support for directories and files in lf. It uses the standard LS_COLORS environment variable or dircolors configuration file to determine the colors for different file types. The colors are applied when displaying the file list in lf, making it easier to distinguish between directories, files, and other types of entries. This feature enhances the visual experience and improves usability for users who prefer color-coded file listings. The implementation includes parsing the LS_COLORS variable, applying the appropriate color codes, and ensuring compatibility with various terminal emulators. Additionally, the feature allows users to customize their color schemes by modifying the LS_COLORS variable or using a dircolors configuration file, providing flexibility and personalization options for the user interface. Overall, this feature upgrade significantly enhances the visual appeal and 

*2026-12-01T10:49:08-06:00* - DOCUMENTATION UPDATE 

*2026-12-01T10:41:52-06:00* - FIX: Errors only flag was not being set properly. 

*2026-12-01T09:13:54-06:00* - FIX: remove extraneous build.sh file 

*2026-12-01T09:05:46-06:00* - DOCUMENTATION UPDATES 

*2026-12-01T08:21:08-06:00* - DOCUMENTATION UPDATES 

*2026-11-30T13:20:24-06:00* - FIXES CMakeLists.txt failed to build the manual page lf.1.gz because the source file docs/lf.1.md was not listed in the CMakeLists.txt file. This commit adds the missing source file to the CMakeLists.txt file, allowing the manual page to be built successfully. 

*2026-11-30T10:40:22-06:00* - FEATURE UPGRADE Fine tuned memory management components. We have integrated a Treiber stack to recycle exhausted slots for the Vyukov lock-free ring Queue. The result is unlimited size and unprecedented file finder performance. 

*2026-11-28T19:49:19-06:00* - DOCUMENTATION UPDATE 

*2026-11-28T19:06:36-06:00* - DOCUMENTATION UPDATES 

*2026-11-27T20:46:45-06:00* - DOCUMENTATION UPDATES 

*2026-11-27T15:51:34-06:00* - DOCUMENTATION UPDATE 

*2026-11-27T15:46:18-06:00* - UPGRADE - Memory model upgrades now allow lf to handle directories of unlimited size. 

*2026-11-26T19:45:07-06:00* - DOCUMENTATION UPDATES 

*2026-11-26T19:36:30-06:00* - PERFORMANCE IMPROVEMENTS - lf4.c and lf4.h is currently being used for development of new capabilities related to the lock-free ring buffer. 

*2026-11-25T18:56:26-06:00* - DOCUMENTATION UPDATES 

*2026-11-25T18:48:38-06:00* - UPGRADE: Preparations for activating the new memory model in the next release. This commit includes updates to the README, Makefile, and various source files to ensure compatibility with the upcoming changes. Additionally, new output files for helgrind tests have been added, and some test files have been removed to streamline the testing process. 

*2026-11-24T21:49:11-06:00* - DOCUMENTATION UPDATES 

*2026-11-24T10:56:57-06:00* - DOCUMENTATION UPDATE 

*2026-11-24T10:44:10-06:00* - UPGRADE lf - added code to free exhausted nodes. The next step is to add a tagged Treiber freelist stack and use it to efficiently recycle exhausted nodes. This will allow us to reuse nodes that have been freed, improving memory efficiency and reducing the overhead of frequent allocations. 

*2026-11-23T11:12:49-06:00* - DOCUMENTATION UPDATES 

*2026-11-23T10:44:18-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:58:30-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:53:07-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:36:35-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:32:33-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:30:29-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:16:24-06:00* - DOCUMENTATION UPDATES 

*2026-11-22T14:14:45-06:00* - Initial Upload 

*2026-11-22T14:10:54-06:00* - Add README documentation for lf file finder Added comprehensive documentation for the lf file finder, including benchmarks, usage instructions, and quality assurance results. 

*2026-11-22T14:08:59-06:00* - Initial commit 