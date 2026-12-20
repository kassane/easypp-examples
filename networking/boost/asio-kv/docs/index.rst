Asio KV protocol
================

How does a value get from a command line into a C++ map and back?
The client encodes a command as JSON. The server reads one line at a
time, passes it to :cpp:func:`kv::handle` and sends the reply on its own
line. You can try the same exchange in memory before opening a socket.

Store a value
-------------

Send these two lines on one connection to save and retrieve a list.

.. code-block:: json

   {"op":"set","key":"langs","value":["C++","Rust"]}
   {"op":"get","key":"langs"}

The server replies in order. Notice that the array keeps its type.

.. code-block:: json

   {"ok":true}
   {"ok":true,"value":["C++","Rust"]}

The client helper :cpp:func:`kv::make_set` parses its value as JSON first.
For example, ``42`` becomes a number. To store the two characters as text,
pass ``"42"`` with the quotes. Unquoted text such as ``not json`` falls back
to a string.

Try the protocol without TCP
----------------------------

The following checks come directly from ``src/tests/protocol_test.cpp``.
Run ``easypp test`` to exercise them alongside the store and TCP tests.

.. literalinclude:: ../src/tests/protocol_test.cpp
   :language: cpp
   :start-at: kv::Store store;
   :end-before: // Bad requests
   :dedent: 4

Delete the same key twice and both commands succeed. The ``deleted`` field
tells you which call removed it. A subsequent ``get`` returns an error.

.. code-block:: json

   {"ok":false,"error":"no such key: name"}

.. toctree::
   :maxdepth: 2

   api
