
{
  description = "C++ Vulkan GLFW Development Environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";
  };

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs {
        inherit system;
      };
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [
          libGL
          gcc
          gdb
          cmake
          ninja
          pkg-config
          glfw
          vulkan-headers
          vulkan-loader
          vulkan-tools
          vulkan-validation-layers
          shaderc
          glslang
        ];

        shellHook = ''
          echo "C++ Vulkan Development Environment"
          echo "GCC: $(gcc --version | head -n1)"
          echo "CMake: $(cmake --version | head -n1)"
        '';
      };
    };
}
