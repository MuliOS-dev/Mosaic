{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    pkg-config
    gtk3
    libnotify
    cjson
    miniaudio
    bear
  ];
}
