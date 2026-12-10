# Syntax ideas

## from
Specifies which input parameters the output's lifetime (or provenance)
originates from. It can also be used as an expression to check which input an 
output originates from.

Rust:
```rust
fn select<'a>(x: &'a i32, y: &'a i3) -> &'a i32 {
    if bool.rand() {
        a
    } else {
        b
    }
}

fn main() {
    let mut x: i32 = 6;
    let mut y: i32 = 7;
    let mut z: &i32 = select(&mut x, &mut y);
    // no reasonable rust equivalent
    z += 1;
}
```

Embrial:
```rust
fn select(x *i32, y *i32) *i32 from x, y {
    return if bool.rand(): x else: y;
}

fn main() {
    var x i32 = 6;
    var y i32 = 7;
    var z *i32 = select(&x, &y);

    if z from select.x {
        y += 1;
    } else {
        x += 1;
    }
    z += 1;
}
```

## First Class CLI

math.embrial
```rust
import CLI;
enum CalcType {
    Add,
    Sub
}
module CalcType implements CLI {
    const x i32 = 7; # static

    fn main() {
        const x = struct { id = 37 };
    }
    fn parse(text str) CalcType!CLI.parseError {
        if text == "+": return CalcType.Add;
        if text == "-": return CalcType.Sub;
        throw CLI.parseError("Expected '+' for Add, and '-' for Sub");
    }
}
expose fn add(x i32, y i32) i32: x + y;
expose fn add(x u64, y u64) u64: x + y;
expose fn sub(x i32, y i32) i32: x - y;
expose entrypoint fn calc(x i32, type CalcType, y i32) i32: match type {
    # can do ./app math calc 5 + 5
    # can do ./app math 5 + 5
    Add: add(x,y),
    Sub: sub(x,y)
};
```

main.embrial
```rust
expose import math;

expose fn echo(text str) str: text;

expose const name ?str = null; # only functions exposed to the cli below the
                               # declaration on an exposed global inside of a
                               # module have the declaration as a flag.
                               # ./app/echo "hello" --name="Jeff" is invalid.

entrypoint fn main() { # cannot do ./app main
                       # can do    ./app
    println("Hello \{name orelse "World"}");
}
```

./app
Hello World!
./app --name "Bob"
Hello Bob!
./app echo "hello"
hello
./app echo --name="Bob"
flag "name" is not defined for function 'echo'.
./app math 5 + 5
10
./app math 5 - 5
0
./app math calc 5 + 5
10
./app math add -1 + -2
-3
./app math add (i32.MAX_VAL as u64 + 1 + (i32.MAX_VAL as u64 + 1)
...



## Stuff

```rust
const x i32 = if expr {
    yield 67;
} else {
    yield 69;
}

const x i32 = if expr: 67 else: 69;

const y ?i32 = if expr: if expr: 0 else: 1;
y = if expr {
    if expr {
        yield 0;
    } else {
        yield 1;
    }
} else {
    yield null;
}

loop x += 1 {
    
} else {

}

for values |value, index|, x += 1 {

} else {

}

while condition |c|, x += 1 {

} else {

}

// prec_else can be replaced by if, loop, for, or while
prec_else ... {
    yield expr;
} else {
    yield expr;
}
prec_else ...: expr else {
    yield expr;
}
prec_else ...: expr;
else {
    yield expr;
}
prec_else ... {
    yield expr;
} else: expr;
prec_else ...: expr else: expr;
prec_else ...: expr; 
else: expr;


const w = if y |u| {
    const z i32 = u;
    yield z;
}
w = if y |u|: u else 2;

w = y orelse 2;

const v = if y |u| u else unreachable;
v = y orelse unreachable;
v = y.?;

struct Data1 {
    x ?i32;
}
struct Data {
    x ?i32;
}
const

match expr {
    67 { yield 67; }
}

const x i32 = -10;
const y i32 = x / 2; # truncating division
const z i32 = x // 2; # floor division
```


