#include <forge/forge.h>

char *getname(void)  { return "malloc-nbytes@cadence"; }
char *getver(void)   { return "rolling"; }
char *getdesc(void)  { return "A terminal music player"; }
char *getweb(void)   { return "https://www.github.com/malloc-nbytes/cadence.git/"; }

char *
download(void)
{
        return git_clone("malloc-nbytes", "cadence");
}

int
build(void)
{
        CD("src", return 0);
        CMD(forge_cstr_builder("python3 premake.py --prefix=",
             FORGE_PREFERRED_INSTALL_PREFIX, NULL), return 0);
        if (!make(NULL)) return 0;
        return cmd("strip -v bin/cadence");
}

int
install(void)
{
        CD("src", return 0);
        return make("install");
}

FORGE_GLOBAL pkg package = {
        .name            = getname,
        .ver             = getver,
        .desc            = getdesc,
        .web             = getweb,
        .deps            = NULL,
        .msgs            = NULL,
        .suggested       = NULL,
        .rebuild         = NULL,
        .download        = download,
        .build           = build,
        .install         = install,
        .uninstall       = NULL,
        .update          = forge_pkg_git_update,
        .get_changes     = forge_pkg_git_pull,
};
