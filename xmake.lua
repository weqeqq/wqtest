set_project("weqeqq.test")
set_languages("c++23")
add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")

set_policy("build.c++.modules.std", false)

add_repositories("weqeqq.repo https://github.com/weqeqq/xmake-repo.git")
add_requires("weqeqq.terminal ~0.2.0", "weqeqq.cli ~0.2.0")

-- stylua: ignore start

target("weqeqq.test")
    set_kind("static")
    add_files("sources/*.cppm", { public = true })
    add_files("sources/impl/*.cppm")
    add_packages("weqeqq.terminal", "weqeqq.cli")

target("weqeqq.test.main")
    set_kind("static")
    add_deps("weqeqq.test")
    add_files("sources/main/entry.cc")
    add_packages("weqeqq.terminal", "weqeqq.cli")
