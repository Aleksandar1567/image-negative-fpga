# Image Negative — DE1-SoC FPGA

A hardware-accelerated image negative system implemented on the Intel DE1-SoC (Cyclone V) FPGA board. Built as part of the VLSI/MS1DVS Lab 2 course assignment.

## Overview

The system reads an input image, inverts each pixel value (producing a photographic negative), and outputs the result. Data movement between memory and the processing core is handled via a memory-to-memory Scatter-Gather DMA (m2m SGDMA) controller.

## Project Structure

| Folder / File | Description |
|---|---|
| `Image_Negative_System.qsys` | Platform Designer (Qsys) system definition |
| `Image_Negative.bdf` | Top-level block diagram |
| `acc_linear_function.vhd` | VHDL accelerator implementing the negation function |
| `software/` | Nios II software (driver + application) |
| `simulation/modelsim/` | ModelSim simulation files |
| `output_files/` | Compiled bitstream and report files |
| `pin_assign_de1soc.tcl` | Pin assignment script for DE1-SoC |

## Requirements

- Intel Quartus Prime (tested version compatible with Cyclone V)
- Nios II EDS (Eclipse-based IDE for software)
- ModelSim for simulation
- DE1-SoC development board

## Getting Started

1. Open `Image_Negative_System.qpf` in Quartus Prime.
2. Run **Platform Designer** to regenerate the Qsys system if needed.
3. Compile the project (`Processing → Start Compilation`).
4. Program the board using the generated `.sof` file from `output_files/`.
5. Open the Nios II EDS, import the project from `software/`, build and run.

## How It Works

The Nios II soft processor orchestrates the pipeline:

1. Source image is stored in on-chip or off-chip memory.
2. The m2m SGDMA transfers pixel data to the `acc_linear_function` accelerator.
3. The accelerator applies the negation: `output = 255 − input` per pixel channel.
4. The result is DMA-transferred back to memory and can be read out or displayed.

## Board

Intel / Terasic **DE1-SoC** — Cyclone V SE (5CSEMA5F31C6)

---

*Lab 2 — MS1DVS / VLSI course, November 2023*
