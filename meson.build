project('gfimgui', 'c', version: '1.0.0')

project_url = ''
project_url_issues = project_url + '/issues/new'

conf = configuration_data()

warnings = []

################################################################################
# Project info

prettyname = 'GFIMGUI'
full_name  = 'Grayfox Imgui'

# General version
gfimgui_version = meson.project_version()

compiler = meson.get_compiler('c')
fs = import('fs')

common_cflags = compiler.get_supported_arguments([
        '-pedantic',
        '-Wfloat-equal',
        '-Wshadow',
        '-Wpointer-arith',
        '-Winit-self',
        '-Wno-unused-function',
        '-Wno-unused-parameter',
        '-Wno-unreachable-code',
        '-Wstrict-prototypes',
    ])

################################################################################
# Dependencies

# math
m_dep = compiler.find_library('m', required : false)

# SDL3

# 1. Check in the system
sdl3_dep = dependency('sdl3', required : false)

# 2. Check in third_party/sdl3
if not sdl3_dep.found() and fs.is_dir('third_party/sdl3')
  inc_manual = include_directories('third_party/sdl3/include')
  lib_dir_manual = meson.current_source_dir() / 'third_party/sdl3/lib'

  sdl3_lib = compiler.find_library('SDL3', dirs : [lib_dir_manual], required : true)
  sdl3_dep = declare_dependency(
    include_directories : inc_manual,
    dependencies : [sdl3_lib]
  )
endif

# 3. Use fallback from subprojects/sdl3.wrap
if not sdl3_dep.found()
  sdl3_dep = dependency('sdl3', fallback : ['sdl3', 'sdl3_dep'])
endif

################################################################################


incInclude = include_directories('include')
srcInclude  = include_directories('src')
thirdInclude = include_directories('third_party')

subdir('src')
subdir('examples')
subdir('tests')
