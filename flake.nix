{
  description = "weqeqq.test: C++23 macro-free testing framework on modules";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs =
    { nixpkgs, ... }:
    let
      supportedSystems = [
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];
      forEachSystem = nixpkgs.lib.genAttrs supportedSystems;
    in
    {
      devShells = forEachSystem (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          llvm = pkgs.llvmPackages_latest;
        in
        {
          default = pkgs.mkShell.override { stdenv = llvm.stdenv; } {
            hardeningDisable = [ "fortify" ];

            packages = [
              llvm.clang-tools
              llvm.lldb
              pkgs.xmake
              pkgs.ninja
            ];

            shellHook = ''
              export CC=clang
              export CXX=clang++
            '';
          };
        }
      );
    };
}
