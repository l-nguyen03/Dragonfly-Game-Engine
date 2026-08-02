{
  description = "dragonfly game engine";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = {nixpkgs, ...}: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};

    dragonfly = pkgs.stdenv.mkDerivation {
      pname = "dragonfly";
      version = "0.1.0";

      src = pkgs.lib.cleanSource ./.;

      nativeBuildInputs = with pkgs; [
        cmake
        ninja
      ];

      buildInputs = with pkgs; [
        sfml
      ];

      cmakeFlags = [
        "-GNinja"
      ];
    };
  in {
    packages.${system} = {
      inherit dragonfly;
      default = dragonfly;
    };

    devShells.${system}.default = pkgs.mkShell {
      packages = with pkgs; [
        cmake
        ninja
        pkg-config
        gcc
        gdb
        ccache
        sfml
      ];

      env = {
        CMAKE_GENERATOR = "Ninja";
        CMAKE_EXPORT_COMPILE_COMMANDS = "1";
      };
    };
  };
}
