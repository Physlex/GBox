gbox_binary(trepidation)

gbox_import(sdl3 PACKAGE SDL3 COMPONENTS SDL3-shared LINK SDL3::SDL3-shared)
gbox_import(microlog PACKAGE microlog LINK microlog::microlog)

gbox_dependencies(
  runtime
  core
)
