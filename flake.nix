{
  description = "myOS dev shell (CMake + GRUB + QEMU) for NixOS";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs { inherit system; };
      in
      {
        devShells.default = pkgs.mkShell {
          packages = with pkgs; [
            # Build tooling
            cmake
            gnumake
            ninja

            # Toolchain (our kernel is freestanding, no libc)
            clang
            lld
            llvmPackages.bintools

            # ISO creation (GRUB) + runtime (QEMU)
            grub2
            xorriso
            mtools
            qemu

            # Debugging / convenience
            gdb
            ripgrep
          ];

          shellHook = ''
            echo "myOS: dev shell ready (cmake/ninja/clang/grub-mkrescue/xorriso/qemu)"
          '';
        };
      });
}
