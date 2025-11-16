project('tidy-valadoc-gir', 'c',
  version: '0.1.0',
  license: 'MIT',
  default_options: ['c_std=c11', 'warning_level=3']
)

deps = [ dependency('libxml-2.0') ]
sources = files('src/main.c')

executable(meson.project_name(), sources, dependencies: deps)
