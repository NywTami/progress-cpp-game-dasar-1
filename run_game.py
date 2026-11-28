#!/usr/bin/env python3
"""
Script untuk mengompilasi dan menjalankan RPG Game
"""
import subprocess
import sys
import os
import time

def find_gcc():
    """Mencari compiler GCC yang terinstall"""
    possible_paths = [
        r'C:\mingw64\bin\g++.exe',
        r'C:\Program Files\mingw-w64\x86_64-8.1.0-posix-seh-rt_v6-rev0\mingw64\bin\g++.exe',
        r'C:\msys64\mingw64\bin\g++.exe',
        r'C:\msys64\usr\bin\g++.exe',
        os.path.expandvars(r'%LOCALAPPDATA%\Programs\mingw-w64\bin\g++.exe'),
        r'D:\mingw64\bin\g++.exe',
        r'C:\Program Files\LLVM\mingw-w64\bin\g++.exe',
    ]
    
    for path in possible_paths:
        if os.path.exists(path):
            return path
    
    return None

def compile_game():
    """Mengompilasi game RPG"""
    print("Mencari compiler C++...")
    
    gcc_path = find_gcc()
    if not gcc_path:
        print("\n" + "="*60)
        print("COMPILER TIDAK DITEMUKAN!")
        print("="*60)
        print("\nSilakan install MinGW-w64 terlebih dahulu:")
        print("1. Download dari: https://github.com/brechtsanders/winlibs_mingw")
        print("2. Extract ke C:\\mingw64")
        print("3. Tambahkan C:\\mingw64\\bin ke PATH")
        print("\nAtau gunakan winget:")
        print("  winget install --id BrechtSanders.WinLibs.POSIX.UCRT")
        print("\nSetelah install, restart terminal dan jalankan script ini lagi.")
        print("="*60)
        return False
    
    print(f"Compiler ditemukan: {gcc_path}")
    
    # Kompilasi
    src_file = r"D:\WEB\c++\rpg_game.cpp"
    exe_file = r"D:\WEB\c++\rpg_game.exe"
    
    print("Mengompilasi game...")
    
    try:
        result = subprocess.run([gcc_path, '-std=c++17', '-o', exe_file, src_file],
                              capture_output=True, text=True, timeout=120)
        
        if result.returncode == 0:
            print("Kompilasi berhasil!")
            return True
        else:
            print("Kompilasi gagal!")
            print("Error:")
            print(result.stderr)
            return False
            
    except Exception as e:
        print(f"Error saat kompilasi: {e}")
        return False

def run_game():
    """Menjalankan game RPG"""
    exe_file = r"D:\WEB\c++\rpg_game.exe"
    
    if not os.path.exists(exe_file):
        print("Game belum dikompilasi. Jalankan fungsi compile_game() dulu.")
        return False
    
    print("\nMenjalankan game RPG...")
    print("="*60)
    
    try:
        subprocess.run([exe_file], cwd=r"D:\WEB\c++")
        return True
    except Exception as e:
        print(f"Error menjalankan game: {e}")
        return False

if __name__ == "__main__":
    print("="*60)
    print("LEGENDS OF C++ REALM - RPG Game Runner")
    print("="*60)
    
    if compile_game():
        input("\nTekan Enter untuk menjalankan game...")
        run_game()
