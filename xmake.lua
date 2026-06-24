set_project("weqeqq.test")
set_languages("c++23")
add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")

set_policy("build.c++.modules.std", false)

-- stylua: ignore start

target("weqeqq.test")
    set_kind("static")
    add_files("sources/*.cppm", { public = true })

target("weqeqq.test.main")
    set_kind("static")
    add_deps("weqeqq.test")
    add_files("sources/main/entry.cc")
