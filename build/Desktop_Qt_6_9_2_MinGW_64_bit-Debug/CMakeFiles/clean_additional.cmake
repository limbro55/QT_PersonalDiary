# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\PersonalDiary_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\PersonalDiary_autogen.dir\\ParseCache.txt"
  "PersonalDiary_autogen"
  )
endif()
