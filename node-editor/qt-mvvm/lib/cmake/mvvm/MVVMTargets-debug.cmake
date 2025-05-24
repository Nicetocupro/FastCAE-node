#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "MVVM::Model" for configuration "Debug"
set_property(TARGET MVVM::Model APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MVVM::Model PROPERTIES
  IMPORTED_IMPLIB_DEBUG "${_IMPORT_PREFIX}/lib/mvvm_model.lib"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/bin/mvvm_model.dll"
  )

list(APPEND _cmake_import_check_targets MVVM::Model )
list(APPEND _cmake_import_check_files_for_MVVM::Model "${_IMPORT_PREFIX}/lib/mvvm_model.lib" "${_IMPORT_PREFIX}/bin/mvvm_model.dll" )

# Import target "MVVM::ViewModel" for configuration "Debug"
set_property(TARGET MVVM::ViewModel APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MVVM::ViewModel PROPERTIES
  IMPORTED_IMPLIB_DEBUG "${_IMPORT_PREFIX}/lib/mvvm_viewmodel.lib"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/bin/mvvm_viewmodel.dll"
  )

list(APPEND _cmake_import_check_targets MVVM::ViewModel )
list(APPEND _cmake_import_check_files_for_MVVM::ViewModel "${_IMPORT_PREFIX}/lib/mvvm_viewmodel.lib" "${_IMPORT_PREFIX}/bin/mvvm_viewmodel.dll" )

# Import target "MVVM::View" for configuration "Debug"
set_property(TARGET MVVM::View APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(MVVM::View PROPERTIES
  IMPORTED_IMPLIB_DEBUG "${_IMPORT_PREFIX}/lib/mvvm_view.lib"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/bin/mvvm_view.dll"
  )

list(APPEND _cmake_import_check_targets MVVM::View )
list(APPEND _cmake_import_check_files_for_MVVM::View "${_IMPORT_PREFIX}/lib/mvvm_view.lib" "${_IMPORT_PREFIX}/bin/mvvm_view.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
