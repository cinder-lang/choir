; Choir module 'choir-test'

data $hello int8[15] = { "Hello, Choir!", 10, 0 }

function $printf(ptr, ...) -> int32

function $main(int32 %0, ptr %1) -> int32 {
.entry:
    %2 = call int32 $printf($hello)
    ret int32 $2
}
