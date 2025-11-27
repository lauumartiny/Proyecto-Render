import os
import re
import matplotlib.pyplot as plt
import numpy as np

TIME_DIR = "performance/time"
ENERGY_DIR = "performance/energy"

TEST_CASES = [1, 2, 3, 4]
SIZES = [512, 1024, 2048]

def parse_number(s):
    # Converts string with commas or dots to float
    return float(s.replace('.', '').replace(',', '.'))

def extract_exec_time(filename):
    # Extracts exec time in seconds from the file
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            content = f.read()
            # Searches for "time elapsed" in seconds
            match = re.search(r'([\d,]+)\s*\+\-\s*[\d,]+\s+seconds\s+time\s+elapsed', content)
            if match:
                value = parse_number(match.group(1))
                return value
    except:
        pass
    return 0

def extract_energy(filename):
    # Extracts total energy (sum of all Joules) from the ENERGY file
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            content = f.read()
            
            # Sums all values in Joules (energy-pkg, energy-cores, energy-ram)
            joules_matches = re.findall(r'([\d,]+)\s*Joules\s+power/energy', content)
            total_energy = sum(parse_number(m) for m in joules_matches)
            
            return total_energy
    except:
        pass
    return 0

def get_data_by_test_cases():
    #Gets data for AOS and SOA for test cases 1-4
    aos_time = []
    soa_time = []
    aos_energy = []
    soa_energy = []
    
    for i in TEST_CASES:
        aos_time_file = os.path.join(TIME_DIR, f"aos_test{i}.txt")
        soa_time_file = os.path.join(TIME_DIR, f"soa_test{i}.txt")
        
        if os.path.exists(aos_time_file):
            aos_time.append(extract_exec_time(aos_time_file))
        else:
            aos_time.append(0)
            
        if os.path.exists(soa_time_file):
            soa_time.append(extract_exec_time(soa_time_file))
        else:
            soa_time.append(0)
        
        aos_energy_file = os.path.join(ENERGY_DIR, f"aos_test{i}.txt")
        soa_energy_file = os.path.join(ENERGY_DIR, f"soa_test{i}.txt")
        
        if os.path.exists(aos_energy_file):
            energy= extract_energy(aos_energy_file)
            aos_energy.append(energy)
        else:
            aos_energy.append(0)
            
        if os.path.exists(soa_energy_file):
            energy = extract_energy(soa_energy_file)
            soa_energy.append(energy)
        else:
            soa_energy.append(0)
    
    return aos_time, soa_time, aos_energy, soa_energy

def get_data_by_size():
    aos_time = []
    soa_time = []
    aos_energy = []
    soa_energy = []
    
    for size in SIZES:
        aos_time_file = os.path.join(TIME_DIR, f"aos_test1_{size}.txt")
        soa_time_file = os.path.join(TIME_DIR, f"soa_test1_{size}.txt")
        
        if os.path.exists(aos_time_file):
            aos_time.append(extract_exec_time(aos_time_file))
        else:
            aos_time.append(0)
            
        if os.path.exists(soa_time_file):
            soa_time.append(extract_exec_time(soa_time_file))
        else:
            soa_time.append(0)
        
        aos_energy_file = os.path.join(ENERGY_DIR, f"aos_test1_{size}.txt")
        soa_energy_file = os.path.join(ENERGY_DIR, f"soa_test1_{size}.txt")
        
        if os.path.exists(aos_energy_file):
            energy = extract_energy(aos_energy_file)
            aos_energy.append(energy)
        else:
            aos_energy.append(0)
            
        if os.path.exists(soa_energy_file):
            energy = extract_energy(soa_energy_file)
            soa_energy.append(energy)
        else:
            soa_energy.append(0)
    
    return aos_time, soa_time, aos_energy, soa_energy

# ============ GRAPHS BY TEST CASES (1-4) ============

# Get data by test cases
aos_time_tc, soa_time_tc, aos_energy_tc, soa_energy_tc = get_data_by_test_cases()

# Calculate power (Energy / Time)
aos_power_tc = [e/t if t > 0 else 0 for e, t in zip(aos_energy_tc, aos_time_tc)]
soa_power_tc = [e/t if t > 0 else 0 for e, t in zip(soa_energy_tc, soa_time_tc)]

# Create figure with 3 subplots for test cases
fig1, axes1 = plt.subplots(1, 3, figsize=(15, 4))

# Plot 1: Execution Time (Test Cases)
axes1[0].plot(TEST_CASES, aos_time_tc, marker='o', label='AOS', linewidth=2, markersize=8)
axes1[0].plot(TEST_CASES, soa_time_tc, marker='s', label='SOA', linewidth=2, markersize=8)
axes1[0].set_xlabel('Test Cases', fontsize=11)
axes1[0].set_ylabel('Exec Time (seconds)', fontsize=11)
axes1[0].set_title('Exec Time - Test Cases', fontsize=12, fontweight='bold')
axes1[0].legend(fontsize=10)
axes1[0].grid(True, alpha=0.3)
axes1[0].set_xticks(TEST_CASES)

# Plot 2: Energy Usage (Test Cases)
axes1[1].plot(TEST_CASES, aos_energy_tc, marker='o', label='AOS', linewidth=2, markersize=8)
axes1[1].plot(TEST_CASES, soa_energy_tc, marker='s', label='SOA', linewidth=2, markersize=8)
axes1[1].set_xlabel('Test Cases', fontsize=11)
axes1[1].set_ylabel('Energy Usage (Joules)', fontsize=11)
axes1[1].set_title('Energy Usage - Test Cases', fontsize=12, fontweight='bold')
axes1[1].legend(fontsize=10)
axes1[1].grid(True, alpha=0.3)
axes1[1].set_xticks(TEST_CASES)

# Plot 3: Power (Test Cases)
axes1[2].plot(TEST_CASES, aos_power_tc, marker='o', label='AOS', linewidth=2, markersize=8)
axes1[2].plot(TEST_CASES, soa_power_tc, marker='s', label='SOA', linewidth=2, markersize=8)
axes1[2].set_xlabel('Test Cases', fontsize=11)
axes1[2].set_ylabel('Power (Joules/second)', fontsize=11)
axes1[2].set_title('Power - Test Cases', fontsize=12, fontweight='bold')
axes1[2].legend(fontsize=10)
axes1[2].grid(True, alpha=0.3)
axes1[2].set_xticks(TEST_CASES)

plt.tight_layout()
plt.savefig('performance_plots_testcases.png', dpi=300, bbox_inches='tight')
print("Graphs generated: performance_plots_testcases.png")
plt.show()

# ============ GRAPHS BY SIZE (512, 1024, 2048) ============

# Get data by size (config1, scene1)
aos_time_bs, soa_time_bs, aos_energy_bs, soa_energy_bs = get_data_by_size()

# Calculate power (Energy / Time)
aos_power_bs = [e/t if t > 0 else 0 for e, t in zip(aos_energy_bs, aos_time_bs)]
soa_power_bs = [e/t if t > 0 else 0 for e, t in zip(soa_energy_bs, soa_time_bs)]

# Create figure with 3 subplots for sizes
fig2, axes2 = plt.subplots(1, 3, figsize=(15, 4))

size_labels = ['512', '1024', '2048']

# Plot 1: Execution Time (Sizes)
axes2[0].plot(SIZES, aos_time_bs, marker='o', label='AOS', linewidth=2, markersize=8, color='#1f77b4')
axes2[0].plot(SIZES, soa_time_bs, marker='s', label='SOA', linewidth=2, markersize=8, color='#ff7f0e')
axes2[0].set_xlabel('Size (bytes)', fontsize=11)
axes2[0].set_ylabel('Exec Time (seconds)', fontsize=11)
axes2[0].set_title('Exec Time - Size (config1, scene1)', fontsize=12, fontweight='bold')
axes2[0].legend(fontsize=10)
axes2[0].grid(True, alpha=0.3)
axes2[0].set_xticks(SIZES)
axes2[0].set_xticklabels(size_labels)

# Plot 2: Energy Usage (Sizes)
axes2[1].plot(SIZES, aos_energy_bs, marker='o', label='AOS', linewidth=2, markersize=8, color='#1f77b4')
axes2[1].plot(SIZES, soa_energy_bs, marker='s', label='SOA', linewidth=2, markersize=8, color='#ff7f0e')
axes2[1].set_xlabel('Size (bytes)', fontsize=11)
axes2[1].set_ylabel('Energy Usage (Joules)', fontsize=11)
axes2[1].set_title('Energy Usage - Size (config1, scene1)', fontsize=12, fontweight='bold')
axes2[1].legend(fontsize=10)
axes2[1].grid(True, alpha=0.3)
axes2[1].set_xticks(SIZES)
axes2[1].set_xticklabels(size_labels)

# Plot 3: Power (Sizes)
axes2[2].plot(SIZES, aos_power_bs, marker='o', label='AOS', linewidth=2, markersize=8, color='#1f77b4')
axes2[2].plot(SIZES, soa_power_bs, marker='s', label='SOA', linewidth=2, markersize=8, color='#ff7f0e')
axes2[2].set_xlabel('Size (bytes)', fontsize=11)
axes2[2].set_ylabel('Power (Joules/second)', fontsize=11)
axes2[2].set_title('Power - Size (config1, scene1)', fontsize=12, fontweight='bold')
axes2[2].legend(fontsize=10)
axes2[2].grid(True, alpha=0.3)
axes2[2].set_xticks(SIZES)
axes2[2].set_xticklabels(size_labels)

plt.tight_layout()
plt.savefig('performance_plots_sizes.png', dpi=300, bbox_inches='tight')
print("Graphs generated: performance_plots_sizes.png")
plt.show()