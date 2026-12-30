{
       inputs={
                nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
                flake-parts.url = "github:hercules-ci/flake-parts";
		}; 

        outputs=inputs@{self,nixpkgs,flake-parts,...}:
        flake-parts.lib.mkFlake {inherit inputs;} {
                
                systems=["x86_64-linux" "x86_64-darwin" "aarch64-darwin" "aarch64-linux"];
                perSystem= {pkgs, system, ...}:{
					devShells.default=pkgs.mkShell {
						buildInputs=[
							pkgs.libgcc
							pkgs.clang
							pkgs.boost
							pkgs.fmt
						];
					};
					packages.default=pkgs.stdenv.mkDerivation {
						name="cppmake";
						version="1.0";
						src=./.;
						buildInputs=[
							pkgs.clang
							pkgs.boost
							pkgs.fmt
						];
						propagatedBuildInputs=[
							pkgs.boost
							pkgs.fmt
						];
						buildPhase=''
							clang++ compile.cpp -o compile -lfmt -lboost_filesystem -lboost_process -lboost_json -I./src -std=c++26
							clang++ install.cpp -o install -lfmt -lboost_filesystem -lboost_process -lboost_json -I./src -std=c++26
							./compile
						'';
						installPhase=''
							./install $out
					'';
					};
				};
        };
}
