#!/usr/bin/env python3
"""Local Dreamcast Quake III Arena decompilation starter. Defaults to start."""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import sys
import tarfile
import zipfile

from tools import analysis, assembler, compiler, disc, matching


def number(text):
    return int(text, 0)


def parser():
    cli = argparse.ArgumentParser(description=__doc__)
    cmd = cli.add_subparsers(dest='command')
    start = cmd.add_parser('start', help='import once, verify, index and show the next task')
    start.add_argument('path', nargs='?', type=Path, help='US .chd, .gdi or Q3_USA.BIN')
    cmd.add_parser('doctor', help='check this machine without changing anything')
    cmd.add_parser('check', help='run offline tests without a disc or compiler')
    cmd.add_parser('next', help='show the first open task')
    asm = cmd.add_parser('asm', help='list common SH-4 instructions by file offset')
    asm.add_argument('offset', type=number)
    asm.add_argument('size', type=number, nargs='?', default=64)
    ref = cmd.add_parser('reference', help='index string leads in a local id source checkout')
    ref.add_argument('repo', type=Path)
    setup = cmd.add_parser('compiler', help='install local tools and test the recorded C units')
    group = setup.add_mutually_exclusive_group(required=True)
    group.add_argument('--kodachi', type=Path, help='build native SHC from this shcdecomp checkout')
    group.add_argument('--fetch', action='store_true', help='download SHA-pinned stock SHC and Linux Wibo')
    match = cmd.add_parser('match', help='compile every C unit and compare to the US disc')
    match.add_argument('--hash-only', action='store_true', help='check compiled hashes without the disc')
    match.add_argument('--image', choices=('game', 'intro'), help='only one program; the default is both')
    probe = cmd.add_parser('probe', help='try a self-contained C file without changing progress')
    probe.add_argument('source', type=Path)
    probe.add_argument('offset', type=number, nargs='?')
    probe.add_argument('size', type=number, nargs='?')
    probe.add_argument('--strategy', choices=compiler.STRATEGIES, default='speed')
    probe.add_argument('--section', action='append', default=[], metavar='NAME=ADDRESS',
                       help='RAM address of a data section that only other units refer to')
    probe.add_argument('--compiler', choices=compiler.RELEASES, default='r13')
    probe.add_argument('--image', choices=('game', 'intro'), default='game')
    return cli


def doctor():
    print('Host', platform.system(), platform.machine(), 'Python', platform.python_version())
    print('CHD reader', disc.chdman() or 'missing (only needed for .chd)')
    for release in compiler.RELEASES:
        try:
            print('SHC', release, *compiler.driver(release))
        except ValueError as e:
            print(e)
    try:
        print('SH-4 assembler', assembler.assembler())
    except ValueError as e:
        print(e)
    if (disc.ORIG / disc.MAIN).is_file():
        disc.read_game()
        print('Verified local game for', disc.RELEASE)
    else:
        print('Waiting for a US disc or Q3_USA.BIN in input/.')


def main():
    args = parser().parse_args()
    if args.command == 'doctor':
        doctor()
    elif args.command == 'check':
        subprocess.run([sys.executable, '-m', 'unittest', 'discover', '-s', 'tests', '-v'],
                       cwd=disc.ROOT, check=True)
    elif args.command == 'compiler':
        if args.fetch:
            compiler.fetch()
        else:
            compiler.build_kodachi(args.kodachi)
        os.environ['SHC_DIR'] = str(compiler.STOCK if args.fetch else compiler.NATIVE)
        matching.match_all(hash_only=not (disc.ORIG / disc.MAIN).is_file())
    elif args.command == 'match':
        matching.match_all(args.hash_only, (args.image,) if args.image else ('game', 'intro'))
    elif args.command == 'asm':
        analysis.listing(disc.read_game(), args.offset, args.size)
    elif args.command == 'probe':
        matching.probe(args.source, args.offset, args.size, args.strategy, args.compiler,
                       {n: number(a) for n, a in (s.split('=', 1) for s in args.section)},
                       matching.image_named(args.image))
    elif args.command == 'reference':
        analysis.reference(disc.read_game(), args.repo)
    elif args.command == 'next':
        analysis.next_task(matching.units())
    else:
        game = disc.start(getattr(args, 'path', None))
        print(f'Verified {disc.RELEASE}, {disc.MAIN} ({len(game):,} bytes).')
        analysis.analyze(game)
        try:
            compiler.driver()
        except ValueError:
            print('Analysis ready. No C compiled. See README.md for the optional compiler step.')
            analysis.next_task(matching.units())
        else:
            # Show the next task even when match stops on a missing compiler or assembler.
            try:
                matching.match_all()
            finally:
                analysis.next_task(matching.units())


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, OSError, subprocess.SubprocessError,
            zipfile.BadZipFile, tarfile.TarError) as error:
        sys.exit(f'Stopped. {error}')
