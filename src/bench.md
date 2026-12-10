

## File Finder Benchmarks - The Contenders

### GNU find - Considered to be the Gold standard of file finders. It is the
most widely used and has been around for decades. It is very reliable and has a lot of options.


### fd - A modern alternative to find. It is written in Rust and is designed to be fast and user-friendly. It has a simpler syntax and is easier to use than find. fd is renowned for its incredible speed and efficiency, making it a popular choice for developers and system administrators.

### lf - A new and modern file finder. It is written in C23 and is designed to be ridiculously fast and efficient. It has a simple syntax and is easy to use with many powerful features. lf is designed to be a drop-in replacement for find and fd, and it is compatible with both, probably borrowing more from fd than find. lf is designed to be the fastest file finder available, nearing the absolute capability of the machine. Ten times faster than find and three times faster than fd, lf is the fastest file finder available.


## lf Benchmarks

------------------------------------------------

### find /home/bill

0.40user 0.45system 0:00.86elapsed 99%CPU (0avgtext+0avgdata 35108maxresident)k
0inputs+0outputs (0major+12116minor)pagefaults 0swaps
found 451127 files

------------------------------------------------

### ./lf -F -H /home/bill

0.19user 0.59system 0:00.07elapsed 1038%CPU (0avgtext+0avgdata 62348maxresident)k
0inputs+0outputs (0major+998minor)pagefaults 0swaps
expected 451126 files, found 451126 files

------------------------------------------------

### fd . -H -I /home/bill

0.93user 0.67system 0:00.28elapsed 567%CPU (0avgtext+0avgdata 46828maxresident)k
0inputs+0outputs (0major+13412minor)pagefaults 0swaps
expected 451126 files, found 451126 files
