test_names = [
  'test_layout',
  'test_grid',
]

foreach name : test_names
  exe = executable(name,
    name + '.c',
    include_directories : [incInclude, srcInclude],
    dependencies : [gfimgui_dep],
    # force asserts to run in release build with -UNDEBUG
    c_args : common_cflags + ['-UNDEBUG']
  )

  test(name, exe)
endforeach
