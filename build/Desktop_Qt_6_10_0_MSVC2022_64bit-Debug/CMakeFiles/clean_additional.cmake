# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BankGUI_autogen"
  "CMakeFiles\\BankGUI_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BankGUI_autogen.dir\\ParseCache.txt"
  )
endif()
