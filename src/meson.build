gfimgui_sources = files(
  'core/ui_cache.c',
  'core/ui_hash.c',
  'font/ui_font.c',
  'gui/ui_main.c',
  'third_party/sbl_impl.c',
  'widgets/ui_frame.c',
  'widgets/ui_icon.c'
)

gfimgui_lib = library('gfimgui',
  gfimgui_sources,
  include_directories : [incInclude, srcInclude, thirdInclude],
  c_args : common_cflags,
  dependencies : [m_dep, sdl3_dep],
  install : true
)

gfimgui_dep = declare_dependency(
  include_directories : incInclude,
  link_with : gfimgui_lib,
  dependencies : [sdl3_dep, m_dep]
)
