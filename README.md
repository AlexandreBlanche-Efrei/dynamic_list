# Dynamic list with hidden implementation

This project is an attempt at implementing the *PImpl idiom* (Pointer to IMPLementation) C++ technique to C.

The file ``list.h`` declares a dynamic list type, without specifying its implementation. Two implementations are provided, in files ``list_array_impl.c`` and ``list_linked_list_impl.c``.

This allows to use a public interface with private implementation details, without resorting to ``void *`` pointers. The data type itself is only defined in ``datatype.h`` and independent from the ``list`` interface.   
Even the compilation time is reduced: when the implementation of the ``list`` type is modified (in particular the ``ListImpl`` type), only the corresponding ``.c`` file must me recompiled. As long as the interface does not change, the files using the ``list`` type do not have to be recompiled.