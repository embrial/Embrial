# Embrial Language Specification

## AI Assistance Disclosure
This language specification was written with AI assistance from ChatGPT and
Gemini. All ideas, and concepts are human generated. All text was written by
hand, edited by AI for clarity, tone, and spelling, then edited again to reduce
AI's typical forced style of writing.

## License:
2026 VIFFX This work is licensed under a Creative Commons Attribution 4.0
International License. 

You are free to share and adapt this specification for any purpose, even
commercially, as long as you give appropriate credit and provide a link to the
license.

## Introduction

Welcome to the Embrial programming language. Embrial is a statically typed
low-level systems programming language, designed to be easy to read. Embrial
syntax is a simple way to write explicit, expressive and memory safe code.

## Notation:

Reword the langauge notation to be more simple

## Source code representation

Source code is Unicode text encoded in UTF-8. Source code other than
identifiers are not canonicalized meaning that a single accented code point is
distinct from the same glyph constructed from combining the code point for the
accent and the letter. Hence forth, a single Unicode code point will be
referred to as a character. It is an error if the file is not valid UTF-8.

The compiler may disallow the NULL character '\u000000' or may ignore
'\u00FEFF' in the source text. The byte order mark will be removed if it is the
first character of the source code.

In Embrial identifiers are canonicalized using Unicode Normalization Form C,
(NFC). Thus two identifiers are identical if their normalized forms are
identical regardless of their original code point sequences. 

## Characters:

## Comments

Comments are used to document programs. Embrial programs are self documenting
based on where comment occur. Embrial has a single form of comment, beginning
with a hashtag '#', followed by an arbitrary sequence of characters, ending
with a newline character '\n'.

    #block spec/comments.txt

Comments may occur only at the end of a line. Nested comments are impossible
considering that every character between the first '#' on a line, until the
newline at the end of the line is comment, meaning that any '#' enclosed in
that region is a commented character.

A block comment consists of multiple lines directly adjacent single line
comments without any interrupting code between them. When converting them to
equivalent text they are aligned by the '#' symbol. There may be whitespace
between adjacent comments, however a full line of whitespace separating to
single line comment splits them into two distinct block comments.

Comment:

    #block

Resulting text:
    
    #block


## Keywords:

    #keywords

## Operators and punctuation:

    Basic  Wrapping  Saturating  Assigning  Wrapping   Saturating
    +       +%       +|          +=         +%=        +|=
    -      -%        -|          -=         -%=        -|=
    *      *%        *|          *=         *%=        %|=
    /                            /=                       
    //                           //=
    %                            %=                       
    <<              <<|         <<=                    >>|=
    >>              >>|         >>=                    >>|=

    Bitwise  Logical  Bitwise assigning
    &         &&       &=
    |         ||       |=
    ^                  ^=
    !

    Braces
    (   )
    [   ]
    {   }

    Single Expression Block
    :

    Dot  Exclusive  Inclusive  Vararg
    .    ..         ..=        ...

               Reference Specifier  Reference to
    Mutable    *                    &
    Immutable  ~                    $

    Allocated Specifier 
    @

    Misc
    ,   ;

## Integer literals
    #block spec/numericLiterals.txt

## Floating point literals
    #block

## Bindings

A binding is an association between a name and data. Bindings are either mutable
or immutable. Mutable and immutable bindings are called variables, and constants
respectively. To declare a binding, first write the mutability, followed by its
type and name.

    #block spec/bindings.txt

Declaring variable and constants follow C-style scoping rules. Two bindings with
the same name cannot be defined in the same scope.

    #block

A binding may be declared without being initialized. Any uninitialized binding
is considered invalid until it assigned a value. Reading from an invalid binding
is a compile-time error.

    #block

After a binding has been initialized, if it is mutable, then it can be assigned
a new value. Otherwise if a binding is immutable, then any additional
assignments after the initialization will result in a compile-time error.

    #block

A binding can be declared and initialized in one line as follows,

    #block

By default all basic bindings follow copy semantics, meaning that during an
assignment the value contained in the source binding is copied to the target
binding. The owned type specifier `@` and mutable reference specifier `*` change
the assignment semantics of the effected bindings to be move semantics. Fields
of structs that use the `@` or `*` type modifier are moved out of the struct
which does not invalidate the whole struct.

## Scopes and blocks

The scope of a binding refers to the region of a program in which that binding
can be accessed. Embrial is statically scoped, meaning that the scope of a
binding can be determined by examining the program text.

A file begins with a single. Opening and closing, curly parenthesis, are used to
delimit the start and end respectively of a smaller region of scope called a
block. The contents of a block, excluding its delimiters is called its scope.
Blocks may contain other blocks.

To determine to which binding an identifier refers to, first search the current
scope for a binding with the given name that appears before the identifier's
usage. If no such binding is found, continue searching enclosing scopes outwards
until either a qualifying biding is found or the start of the file is reached.
If such a binding is found, then the identifier refers to that binding.

    #block spec/scopes.txt

When the compiler sees x as println's first argument on line 5, there is no
binding named x defined in the current scope above the usage. Therefore the
compiler continues it's search upwards until it finds the binding x defined on
line 1.

    #block

When the compiler sees the declaration on line 7 it records that 'x' is defined
in the current scope. This declaration of x shadows the one declared on line 1,
now assignments to x in this scope will affect the binding defined on line 7,
rather then the one defined on line 1. When x is defined again on line 8, the
compiler performs the same search and finds that x was already defined on line
7, and emits an error.

    #block

## Arrays
#keyword by

An array is an ordered sequence of elements of the same type. Its length is
fixed when it is created. Write `[N]T` for an array of `N` elements of type
`T`. If the length is omitted, as in `[]T`, it is inferred from the
initializer.

An array literal can list its elements directly:

    #block spec/arrays.txt

The repeated form `[source; count]` initializes an array with `count` elements
with the value/values specified in the source. A source for instance could be an
iterator that is guaranteed to produce `count` values, or a value like 0 to
initialize each element to zero. 

    #block

A range expression can also initialize an array. The exclusive range
`start..end` includes `start` and excludes `end`, while the inclusive range
`start..=end` includes both bounds. Add `by stride` to specify the step.

    #block

This initializes the array `evens` with the values `0, 2, 4, 6, 8`.

Array indexing starts at zero. Use `array[index]` to access one element. A range
expression can be used to select a region of numbers from another array. In the
code bellow it simply copies the values from the specified indices into a
source array. This is later combined with slices to borrow parts of arrays.

    #block

## Expressions
#keyword try
#keyword catch
#keyword yield

An expression is a combination of operators and operands used to perform
calculations. Operands include literals, function calls, bindings and the like. 
Embrial uses mostly familiar C like operators:

- Arithmetic: `+`, `-`, `*`, `/`, `%`
- Assigning arithmetic: `+=`, `-=`, `*=`, `/=`, `%=`
- Bitwise: `<<`, `>>`, `&`, `|`, `^`
- Logical: `&&`, `||`
- Equality and comparison: `==`, `!=`, `<`, `<=`, `>`, `>=`
- Assignment: `=`

Embrial additionally supports floor division using the `//` since unlike C-like
languages Embrial comments begin with `#`. When performing division on a
negative number like `-1 / 2` it evaluates to `-0.5`, integer division using the
regular `/` operator will round towards zero (truncation) yielding `0` as the
result. Floor division on the other hand will round towards negative infinity
yielding the value `-1`.

    #block spec/expressions.txt

Operator precedence, from highest to lowest, is:

1. Primary expressions, calls, member access, and postfix operators
2. Unary operators
3. Multiplication, division, remainder
4. Addition and subtraction
5. Shifts
6. Bitwise AND
7. Bitwise XOR
8. Bitwise OR
9. Equality
10. Relational comparison
11. Logical AND
12. Logical OR
13. Assignment

Parentheses may explicitly control grouping. Operators at the same precedence
level associate from left to right, except assignment operators, which
associate from right to left.

`&&` and `||` use short-circuit evaluation: their right operand is evaluated
only when required. 

Arithmetic results must fit the binding or expression's type. An operation
that exceeds that type's representable range produces an overflow error.

By default, an unhandled overflow causes a panic that unwinds the call stack
and terminates the program. 

    #block

Prefix an expression with `try` to propagate a thrown error to the caller.

    #block

Append `catch` to handle the error locally.

    #block

A catch block may bind the error, execute some relevant error handling code,
propagate the error further, or specify a default value. A `yield` statement can
be used as follows to yield a value as the result of evaluating a block.

    #block

An error resulting can either not be handled, causing a panic should one occur,
be handled using the `try` keyword in prefix to the expression, or be handle
using the `catch` keyword in postfix. Both `try` and `catch` cannot be used on a
single expression at the same time.

For operations that can overflow, Embrial provides saturating and wrapping
variants:

- Append `|` for saturation at the type's minimum or maximum value.
- Append `%` for wrapping arithmetic.
- For assigning variants, place the variant before `=`.

Division never overflows and therefore has no saturating or wrapping variant.
Bit shifts can saturate but do not wrap.

    #block

## Control flow

## Optionals

## Functions
#keyword fn
#keyword return

    #block spec/functionSyntax.txt

A function defines a named sequence of operations that can be executed by
calling it. The function declaration binds a name to a parameter list and a
return type, while the function body contains the statements and expressions
that are run when the function is invoked.

A function declaration has the following general form,

    fn name(parameter1 Type1, parameter2 Type2, ...) ReturnType {
        statement...
    }

Each parameter consists of a name and a type, in the same style as a binding
declaration, except that the mutability keyword is omitted. Parameters are local
mutable bindings that exist for the duration of the function's execution. Their
initial values are passed in as arguments to the function by the caller at the
call site.

The function body is a block that may contain statements, declaration,
control flow, and nested scopes. When a function is invoked, a new stack
frame is created and the arguments are assigned to the parameters (Copy or
Move semantics depending on the type). Local bindings inside the function
are droped when the function returns.

A function may complete normally by reaching the end of its body, or it may
terminate early by executing a return statement. A return statement exits
the current function and, if the function's return type is not void,
provides a value to the caller.

    #block spec/returnStatementSyntax.txt

If the function declares a non-void return type, the returned value must
match that type. If the function's return type is `void`, then it must not
return a value, rendering the first form, `return expression;` illegal. If
the return type is omitted the compiler, may infer the return type from the
set of possible returned values.

    #block spec/functions.txt

For a function whose body consists of a single expression or statement like
the one above, an alternative short hand may be used;

    #block

Function declarations participate in the same scoping rules as other bindings. A
function name is introduced into the current scope when the declaration is
encountered. If a function with the same name and the same signature is declared
in the same scope, the compiler emits an error. A function may refer to or call
itself recursively.

Embrial permits function overloading within the same scope. Two functions may
share the same name when they differ in arity, or in the types of their
parameters. The return type is not used to distinguish overloads. Function
selection is performed at compile time using the argument types supplied at the
call site. If no overload matches, or if multiple overloads match equally well,
the compiler emits an error.

    #block spec/functionOverloading.txt

Function call are expressions. A call consits of a function name or function
expression followed by a parenthesized list of arguments.

    #block spec/functionCalls.txt

The compiler checks that the number and types of argument match a function's
parameter list. At runtime, the expressions in each argument slot are evaluated
and their values are assigned to the corresponding parameters in the function.
Then the fuction body is executed, and the resulting value is used as the value
of the call expression.

## Lambdas

A lambda is a function without a name. A binding's type can be function
signature.

    #block

## Methods
## Enums
## Structs
## Interfaces
## Modules
## Include
## Generics
## Optionals
## Error handling
## Allocators
## Lifetimes
    
## Reference types

Traditional pointer types have too many responsibilities. A pointer may own an
allocation, borrow an object, permit mutation, permit reads, represent the
absence of a value, or point to an array. Embrial divides these responsibilities
into several unique types.

Reference types are types whose values contain the address of another value.
Embrial references are non-null and do not implicitly dereference their target.
A reference is dereferenced explicitly using the .* operator. If a nullable
reference is required, a reference can be combined with the optional type '?'. 

No reference type can outlive the lifetime of the memory to which it refers. See
the section on lifetimes for more details. Brief, if an owning type has a longer
life time then its allocator, or a borrow type has a longer life time then the
binding from which it borrows, then it is invalidated after the shorter life
time ends.

## Owning types

Embrial uses the owning reference type '@T' to represent exclusive ownership
of memory allocated for an instance of type 'T'. The owning type modifier
'@' indicates that the binding owns the memory referenced by the address
that the binding's value represents. A binding whose type is an owning type
is referred to as an owning binding. When a valid owning binding goes out of
scope, the owned memory is released.

Below 'Heap.create<i32>(0)' is used to allocate an 'i32' on the heap and
initialize it with the value '0'. See the section on functions, modules,
generics, and allocators for more details.

    #block spec/ownedTypes.txt

When an owning binding is assigned to another owning binding, ownership of
the allocated memory is moved. Moving ownership first deallocates any memory
owned by the target binding, then the reference contained in the source
binding is copied to the target binding, lastly the source binding is
invalidated. If the s The source binding must not be used until it is
assigned a new value. A constant binding that has been invalidated cannot be
assigned a new value.

    #block

## Non owning types

Non-owning references provide access to memory without transferring
ownership of the referenced memory. In order to ensure that a value cannot
be modified while simultaneously being read by another reference, Embrial
separates non-owning reference into two mutually exclusive reference types,
mutable references, and immutable references. At any given time, a binding's
memory can either be borrowed by a single mutable reference or by multiple
immutable references but not both at the same time.

### Mutable references

To specify that binding's type is a mutable reference to a type 'T', use the
mutable reference modifier '*' in prefix before type '*T'. As stated
above a mutable reference does not own the underlying memory of the data it
refers to. Instead it borrows access to the memory, and permits both reading
and writing to the data through the mutable reference. To create a mutable
reference to a binding x, use the get mutable reference operator '&' in
prefix before the binding's name `&x`.

    #block spec/mutableReferences.txt

### Immutable references

To specify that binding's type is an immutable reference to a type 'T', use
the immutable reference modifier '~' in prefix before type '~T'. As stated
above an immutable reference does not own the underlying memory of the data
it refers to. Instead it borrows access to the memory, and permits both
reading and writing to the data through the immutable reference. To create
an mutable reference to a binding x, use the get immutable reference
operator '$' in prefix before the binding's name `$x`.

    #block spec/immutableReferences.txt

## Slices
## Expose
## Import
## Entry points
## Constraints
## Command Line Interface
