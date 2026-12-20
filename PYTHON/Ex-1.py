from docx import Document
from docx.shared import Inches, Pt
from docx.enum.text import WD_ALIGN_PARAGRAPH
import numpy as np
import matplotlib.pyplot as plt
import os, zipfile, textwrap

outdir = "/mnt/data/ee3203_aashik_outputs"
os.makedirs(outdir, exist_ok=True)

# Aashik's measured spectrum-analyzer data transcribed from the uploaded report.
wave_data = {
    "Sine": {
        "f_khz": np.array([505.96, 262.08, 1080.0]),
        "dbm": np.array([9.8, -12.0, -25.0]),
        "vpp": None
    },
    "Square": {
        "f_khz": np.array([506.0, 258.0, 824.0]),
        "dbm": np.array([11.8, -11.2, -23.5]),
        "vpp": None
    },
    "Triangular": {
        "f_khz": np.array([504.0, 292.32, 1150.0]),
        "dbm": np.array([8.8, -10.0, -29.5]),
        "vpp": None
    }
}

# Convert dBm to peak voltage for a 50-ohm system; phases are assumed zero for illustrative reconstruction.
def dbm_to_vpeak(dbm, R=50.0):
    p_w = 10 ** ((np.asarray(dbm) - 30) / 10)
    vrms = np.sqrt(p_w * R)
    return np.sqrt(2) * vrms

fig_paths = []
for name, data in wave_data.items():
    f = data["f_khz"] * 1e3
    vp = dbm_to_vpeak(data["dbm"])
    f0 = f[0]
    t = np.linspace(0, 5/f0, 20000)
    measured_sum = np.sum(vp[:, None] * np.sin(2*np.pi*f[:, None]*t), axis=0)
    # Idealized reference waveform amplitude based on fundamental component's 50-ohm conversion.
    A = vp[0]
    if name == "Sine":
        reference = A * np.sin(2*np.pi*f0*t)
    elif name == "Square":
        reference = A * np.sign(np.sin(2*np.pi*f0*t))
        reference[reference == 0] = A
    else:
        reference = A * (2/np.pi) * np.arcsin(np.sin(2*np.pi*f0*t))
    fig, ax = plt.subplots(figsize=(9, 4.8))
    ax.plot(t*1e6, measured_sum, linestyle=":", linewidth=1.2, label="Sum of measured spectral components (phase assumed 0)")
    ax.plot(t*1e6, reference, linewidth=1.8, label=f"Idealized {name.lower()} reference from fundamental")
    ax.set_xlabel("Time (µs)")
    ax.set_ylabel("Voltage (V)")
    ax.set_title(f"{name} waveform reconstruction — measured data, f₀ = {f0/1e3:.2f} kHz")
    ax.grid(True, linestyle="--", alpha=0.35)
    ax.legend(loc="best", fontsize=8)
    fig.tight_layout()
    path = os.path.join(outdir, f"{name.lower()}_reconstruction.png")
    fig.savefig(path, dpi=180)
    plt.close(fig)
    fig_paths.append(path)

# MATLAB script, matching user's measured data.
matlab_code = r"""%% EE3203 Lab 03 - waveform reconstruction using Aashik's recorded data
% Measured frequencies and amplitudes are transcribed from Tables 1.1-1.3.
% Conversion assumes a 50-ohm system. Spectral component phases were not
% recorded, so zero phase is assumed for the illustrative summed waveform.
% The idealized waveform is a reference based on the measured fundamental.

clear; clc; close all;

R = 50;  % Spectrum analyzer reference impedance (ohms)

% Aashik's measured values
sine_f_kHz = [505.96 262.08 1080.0];
sine_dBm   = [9.8 -12.0 -25.0];

square_f_kHz = [506.0 258.0 824.0];
square_dBm   = [11.8 -11.2 -23.5];

tri_f_kHz = [504.0 292.32 1150.0];
tri_dBm   = [8.8 -10.0 -29.5];

% Reconstruct and plot each waveform
reconstructWave('Sine', sine_f_kHz, sine_dBm, R);
reconstructWave('Square', square_f_kHz, square_dBm, R);
reconstructWave('Triangular', tri_f_kHz, tri_dBm, R);

function reconstructWave(waveName, f_kHz, dBm, R)
    f = f_kHz * 1e3;              % convert kHz to Hz
    P = 10.^((dBm - 30)/10);       % dBm to watts
    Vrms = sqrt(P * R);            % power to RMS voltage, 50-ohm assumption
    Vpeak = sqrt(2) * Vrms;        % RMS voltage to peak voltage
    f0 = f(1);
    t = linspace(0, 5/f0, 20000);

    % Sum the measured frequency components. Phase was not recorded;
    % zero phase is assumed, so this is an illustrative reconstruction.
    measuredSum = zeros(size(t));
    for k = 1:numel(f)
        measuredSum = measuredSum + Vpeak(k)*sin(2*pi*f(k)*t);
    end

    A = Vpeak(1);
    switch lower(waveName)
        case 'sine'
            reference = A*sin(2*pi*f0*t);
        case 'square'
            reference = A*sign(sin(2*pi*f0*t));
            reference(reference == 0) = A;
        case 'triangular'
            reference = A*(2/pi)*asin(sin(2*pi*f0*t));
    end

    figure('Color','w');
    plot(t*1e6, measuredSum, ':', 'LineWidth', 1.2); hold on;
    plot(t*1e6, reference, 'LineWidth', 1.8);
    grid on;
    xlabel('Time (\mus)');
    ylabel('Voltage (V)');
    title(sprintf('%s reconstruction (f_0 = %.2f kHz)', waveName, f0/1e3));
    legend('Sum of measured spectral components (phase assumed 0)', ...
           ['Idealized ' lower(waveName) ' reference from fundamental'], ...
           'Location','best');
end
"""
m_path = os.path.join(outdir, "EE3203_Aashik_waveform_reconstruction.m")
with open(m_path, "w", encoding="utf-8") as f:
    f.write(matlab_code)

# Build discussion answers document
doc = Document()
sec = doc.sections[0]
sec.top_margin = Inches(0.75)
sec.bottom_margin = Inches(0.75)
sec.left_margin = Inches(0.85)
sec.right_margin = Inches(0.85)

styles = doc.styles
styles["Normal"].font.name = "Times New Roman"
styles["Normal"].font.size = Pt(11)
styles["Normal"].paragraph_format.space_after = Pt(6)

p = doc.add_paragraph()
p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("EC3203: ELECTRICAL AND ELECTRONIC MEASUREMENTS\nLABORATORY 03 — DISCUSSION")
r.bold = True
r.font.size = Pt(15)
p = doc.add_paragraph()
p.alignment = WD_ALIGN_PARAGRAPH.CENTER
p.add_run("Prepared using the recorded values in Aashik's uploaded report").italic = True

doc.add_heading("1. Reconstruction of the three waveforms", level=1)
doc.add_paragraph(
    "The recorded fundamental frequencies were 505.96 kHz for the sine-wave observation, "
    "506 kHz for the square-wave observation, and 504 kHz for the triangular-wave observation. "
    "The recorded secondary peaks and their amplitudes were entered into the MATLAB script. "
    "Since the report does not provide the phase of each spectral component, the summed waveforms "
    "assume zero phase for every component. Therefore, these plots are illustrative reconstructions "
    "from the measured frequency and amplitude values, rather than exact time-domain reproductions. "
    "The voltage conversion also assumes a 50 Ω measurement system."
)
for path in fig_paths:
    name = os.path.basename(path).split("_")[0].capitalize()
    doc.add_picture(path, width=Inches(6.2))
    cap = doc.add_paragraph(f"Figure: {name} waveform reconstruction using the recorded spectrum-analyzer values.")
    cap.alignment = WD_ALIGN_PARAGRAPH.CENTER

doc.add_heading("2. Does the sum of the amplitude components equal the input signal amplitude?", level=1)
doc.add_paragraph(
    "No. The amplitudes recorded in the experiment are expressed in dBm, which is a logarithmic "
    "power unit, so the listed dBm values cannot be added directly to obtain the input amplitude. "
    "Each reading represents the power at one measured frequency. To compare the components, they "
    "must first be converted to linear power or voltage using the measurement impedance. In addition, "
    "the recorded secondary peaks are not all integer multiples of the fundamental frequency, and "
    "their phases were not recorded. The reconstructed sum is therefore only an approximation. "
    "Measurement noise, instrument resolution, source distortion, impedance differences, and the "
    "limited number of recorded peaks can also cause differences from the original time-domain signal."
)

doc.add_heading("3. Is the generated sine wave a pure sine wave?", level=1)
doc.add_paragraph(
    "The recorded result does not show a perfectly pure sine wave. The fundamental peak was measured "
    "at 505.96 kHz with an amplitude of 9.8 dBm. Two additional peaks were also recorded at 262.08 kHz "
    "and 1080 kHz, with amplitudes of −12.0 dBm and −25.0 dBm, respectively. A theoretically pure sine "
    "wave contains only one frequency component. The additional measured peaks indicate that other "
    "frequency components were present during the measurement. They may be caused by distortion, "
    "noise, interference, or measurement-system effects; the available data alone cannot identify "
    "the exact cause."
)

doc.add_heading("4. Industrial applications of a spectrum analyzer", level=1)
doc.add_paragraph(
    "Spectrum analyzers are used in telecommunications and broadcasting to inspect occupied bandwidth "
    "and detect unwanted radio-frequency signals. In electronic manufacturing, they help assess "
    "electromagnetic interference and electromagnetic compatibility. They are also used to test radar, "
    "satellite and avionics equipment, and in research laboratories to examine harmonics, noise and the "
    "frequency response of amplifiers, oscillators and filters."
)

doc.add_heading("5. Expected Smith Chart observations for ideal OPEN, SHORT and LOAD calibration", level=1)
doc.add_paragraph(
    "For an ideal one-port calibration, OPEN has a reflection coefficient close to +1 and appears at "
    "the far-right edge of the Smith Chart; SHORT has a reflection coefficient close to −1 and appears "
    "at the far-left edge. A matched LOAD has a reflection coefficient close to zero and appears at the "
    "centre of the chart. The corresponding ideal reflection magnitudes are approximately 0 dB for OPEN "
    "and SHORT, and tend toward negative infinity dB for a perfectly matched LOAD. Calibration is used "
    "to remove systematic measurement errors; it does not mean that every calibration standard should "
    "produce a 0 dB line."
)

doc.add_heading("6. Difference between ideal and practical calibration", level=1)
doc.add_paragraph(
    "In practice, the calibration traces may not remain at a single ideal point. Small curves or "
    "deviations can result from connector and cable effects, imperfect standards, residual calibration "
    "errors, noise, and instrument limitations. The uploaded report's OPEN and SHORT log-magnitude "
    "screenshots appear approximately flat near 0 dB, while their Smith Chart traces are not presented "
    "as isolated points in every view. The LOAD log-magnitude screenshot also appears near 0 dB, which "
    "does not demonstrate the expected response of an ideally matched load. This should be treated as "
    "a practical observation or possible setup/display issue, not as the ideal LOAD result."
)

doc.add_heading("7. How can antenna resonance frequencies be identified from S-parameter observations?", level=1)
doc.add_paragraph(
    "The antenna's S11 log-magnitude graph contains several dips, indicating frequencies at which less "
    "power is reflected than in the neighbouring frequency regions. These dips are candidate resonance "
    "frequencies. The exact values should be read from the VNA's marker table or exported S11 data; the "
    "small marker text in the uploaded screenshot is not sufficiently clear to transcribe reliably. "
    "A resonance can be checked by examining whether the input reactance is near zero and the input "
    "resistance is near the reference impedance (normally 50 Ω). On the Smith Chart, this corresponds "
    "to a trace crossing the real axis near the chart centre. A dip below −10 dB is often used as a "
    "practical matching criterion, but the graph alone does not establish antenna efficiency or radiation "
    "performance."
)

doc.add_heading("Important note about the measurements", level=1)
doc.add_paragraph(
    "The spectrum-analyzer tables in the uploaded report contain three measured peaks for each waveform. "
    "The MATLAB script uses those exact recorded frequencies and dBm values. No unrecorded peak values "
    "or measured peak-to-peak voltages have been invented. The waveform shapes depend on the stated "
    "50 Ω assumption and zero-phase assumption; use measured phase data or oscilloscope measurements if "
    "an exact time-domain reconstruction is required."
)

doc.add_heading("MATLAB code", level=1)
doc.add_paragraph(
    "The accompanying file EE3203_Aashik_waveform_reconstruction.m generates the three waveform plots "
    "from the values in Tables 1.1–1.3. Run the script in MATLAB. It uses a local function and does not "
    "require the Signal Processing Toolbox."
)

doc_path = os.path.join(outdir, "EE3203_Aashik_Discussion_and_Graphs.docx")
doc.save(doc_path)

# Also create a plain-text code file and bundle all deliverables.
txt_path = os.path.join(outdir, "EE3203_Aashik_waveform_reconstruction.txt")
with open(txt_path, "w", encoding="utf-8") as f:
    f.write(matlab_code)

zip_path = "/mnt/data/EE3203_Aashik_Lab03_Discussion_Graphs_Code.zip"
with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED) as z:
    z.write(doc_path, arcname=os.path.basename(doc_path))
    z.write(m_path, arcname=os.path.basename(m_path))
    z.write(txt_path, arcname=os.path.basename(txt_path))
    for p in fig_paths:
        z.write(p, arcname=os.path.basename(p))

print("Created files:")
print(doc_path)
print(m_path)
print(zip_path)
