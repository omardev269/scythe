# scythe editing rules (for both humans and AI)

* For abstractions, if the abstraction function is to be called at 2-15 callsites in one TU, use SC\_SPECIALSTATIC.
* If it is used across multiple TUs and it is appropriate to put it in an existing header, do not use special static; rather, use SC\_INLINEFUNC.
* If no existing header is appropriate, make a new one and still use SC\_INLINEFUNC.
* For abstractions of 16+ possible use places use standard functions, even across multiple TUs.
* For abstractions of only 1 use place use // abstraction reason (start lowercase) and in the line after it open a scope, then indent with a tab (not spaces) your abstraction code, then return to the opener's indentation and close the scope.
* If a class or struct is needed for a static or inlined abstraction and the abstraction is supposed to be called inside a class or struct method, make the class/struct the first param in the signature if it is needed to use ANY internal data of the caller struct/class.
* Private members, and class instead of struct, should NOT be used in the graphics subsystem, 100%, no exceptions.
* Elsewhere they should not be used except when there is no harm AT ALL that can immediately be thought of.
* Comments are allowed and are recommended for writing about quirks, todo (// TODO: ) in these exact cases) and (specifically needed) the purpose of an interface in its header after its includes.
* For quirks, they should not be in a separate line and must be /\*\*/. For example: (i\_Backbuffer->Release(); /\* we don't care about the backbuffer's texture on this side of the program\*/)
* TODOs were already mentioned, for interface comments (RIGHT AFTER INCLUDES IN THE INTERFACES HEADERS, they should be in /\*\*/ format, the opening and ending lines must not contain text (/\* or \*/ only), but text must be in the lines between the open and the close after \* and a whitespace (like bullet points visually).
* All other comments are to be decreased in frequency and must be one line only (summarized heavily and not very wide, 150 chars as a soft maximum except for the // and whitespace, both of which are to be used before the text)
* Every #if/#ifdef (#ifdef preferred when checking only one thing) is closed, not with else, by #endif plus a comment naming what was checked, e.g. // !THIS\_DEFINED, // WINDOWS, // defined(WINDOWS) || defined(THING).



