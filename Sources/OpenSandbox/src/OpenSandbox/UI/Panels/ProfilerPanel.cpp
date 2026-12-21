#include "OpenSandbox/UI/Panels/ProfilerPanel.h"

#include <algorithm>
#include <string>

#include <imgui.h>

void OpenSandbox::UI::Panels::ProfilerPanel::Draw(Profiling::CPUProfiler& p_cpuProfiler, Profiling::GPUProfiler& p_gpuProfiler, const Context::Driver& p_driver, const Time::Clock& p_clock)
{
	const ImGuiIO& io = ImGui::GetIO();

	ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - PANEL_WIDTH - PANEL_MARGIN, PANEL_MARGIN), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(PANEL_WIDTH, PANEL_HEIGHT), ImGuiCond_FirstUseEver);

	if (!ImGui::Begin("Profiler"))
	{
		ImGui::End();

		return;
	}

	const std::string renderer(p_driver.GetRenderer());

	const float averageFrameRate = p_clock.GetAverageFrameRate();

	ImGui::TextDisabled("%s", renderer.c_str());
	ImGui::Text("Frame: %.2f ms (%.0f FPS)", 1000.0f / averageFrameRate, averageFrameRate);

	if (ImGui::Button(m_isPaused ? "Resume" : "Pause"))
	{
		m_isPaused = !m_isPaused;

		if (m_isPaused)
		{
			p_gpuProfiler.Disable();
			p_cpuProfiler.Disable();
		}
		else
		{
			p_gpuProfiler.Enable();
			p_cpuProfiler.Enable();
			p_cpuProfiler.ClearHistory();
		}
	}

	DrawGPU(p_gpuProfiler);
	DrawCPU(p_cpuProfiler);

	ImGui::End();
}

void OpenSandbox::UI::Panels::ProfilerPanel::DrawGPU(Profiling::GPUProfiler& p_gpuProfiler)
{
	ImGui::SeparatorText("GPU");

	ImGui::Text("GPU frame: %.3f ms (average %.3f ms)", p_gpuProfiler.GetFrameMilliseconds(), p_gpuProfiler.GetAverageFrameMilliseconds());

	if (!m_isPaused)
	{
		m_gpuFrameHistory[m_gpuFrameHistoryOffset] = p_gpuProfiler.GetFrameMilliseconds();
		m_gpuFrameHistoryOffset = (m_gpuFrameHistoryOffset + 1) % GPU_FRAME_HISTORY_SIZE;
	}

	const float historyMax = *std::max_element(m_gpuFrameHistory.begin(), m_gpuFrameHistory.end());

	ImGui::PlotLines("##FrameHistory", m_gpuFrameHistory.data(), static_cast<int>(m_gpuFrameHistory.size()), static_cast<int>(m_gpuFrameHistoryOffset), "GPU frame (ms)", 0.0f, std::max(historyMax * 1.25f, GRAPH_MIN_SCALE), ImVec2(-1.0f, GRAPH_HEIGHT));

	if (ImGui::BeginTable("Scopes", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingStretchProp))
	{
		ImGui::TableSetupColumn("Scope", ImGuiTableColumnFlags_WidthStretch, 3.0f);
		ImGui::TableSetupColumn("Last ms", ImGuiTableColumnFlags_WidthStretch, 1.2f);
		ImGui::TableSetupColumn("Avg ms", ImGuiTableColumnFlags_WidthStretch, 1.2f);
		ImGui::TableSetupColumn("Calls", ImGuiTableColumnFlags_WidthStretch, 1.2f);
		ImGui::TableSetupColumn("Frame", ImGuiTableColumnFlags_WidthStretch, 2.0f);
		ImGui::TableHeadersRow();

		for (const Profiling::GPUProfilerSample& sample : p_gpuProfiler.GetSamples())
		{
			const float indent = static_cast<float>(sample.Depth) * DEPTH_INDENT;
			
			ImGui::TableNextRow();

			ImGui::TableNextColumn();

			if (indent > 0.0f)
			{
				ImGui::Indent(indent);
			}

			ImGui::TextUnformatted(sample.Name.c_str());

			if (indent > 0.0f)
			{
				ImGui::Unindent(indent);
			}

			ImGui::TableNextColumn();
			ImGui::Text("%.3f", sample.Milliseconds);

			ImGui::TableNextColumn();
			ImGui::Text("%.3f", sample.AverageMilliseconds);

			ImGui::TableNextColumn();
			ImGui::Text("%.2f", sample.AverageCalls);

			ImGui::TableNextColumn();

			const std::string overlay = std::to_string(static_cast<int>(sample.Percentage + 0.5f)) + " %";

			ImGui::ProgressBar(std::clamp(static_cast<float>(sample.Percentage / 100.0f), 0.0f, 1.0f), ImVec2(-1.0f, 0.0f), overlay.c_str());
		}

		ImGui::EndTable();
	}
}

void OpenSandbox::UI::Panels::ProfilerPanel::DrawCPU(Profiling::CPUProfiler& p_cpuProfiler)
{
	ImGui::SeparatorText("CPU");

	m_cpuReportTimer += ImGui::GetIO().DeltaTime;

	if (m_isPaused)
	{
		m_cpuReportTimer = 0.0f;
	}
	else if (m_cpuReportTimer >= CPU_REPORT_PERIOD)
	{
		m_cpuReport = p_cpuProfiler.GenerateReport();
		m_cpuReportTimer = 0.0f;

		p_cpuProfiler.ClearHistory();
	}
	else if (m_cpuReport.ScopeReports.empty())
	{
		m_cpuReport = p_cpuProfiler.GenerateReport();
	}

	if (m_cpuReport.ElapsedFrames == 0)
	{
		return;
	}

	std::string threadNames;

	for (size_t i = 0; i < m_cpuReport.WorkingThreadNames.size(); ++i)
	{
		if (threadNames.empty())
		{
			threadNames += " (";
		}

		if (i > 0)
		{
			threadNames += ", " + m_cpuReport.WorkingThreadNames[i];
		}
		else
		{
			threadNames += m_cpuReport.WorkingThreadNames[i];
		}

		if (i == m_cpuReport.WorkingThreadNames.size() - 1)
		{
			threadNames += ")";
		}
	}

	ImGui::Text("Threads: %u%s", static_cast<unsigned int>(m_cpuReport.WorkingThreadNames.size()), threadNames.c_str());

	const double frames = static_cast<double>(m_cpuReport.ElapsedFrames);

	if (ImGui::BeginTable("Scopes", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingStretchProp))
	{
		ImGui::TableSetupColumn("Scope", ImGuiTableColumnFlags_WidthStretch, 3.0f);
		ImGui::TableSetupColumn("ms", ImGuiTableColumnFlags_WidthStretch, 1.2f);
		ImGui::TableSetupColumn("Calls", ImGuiTableColumnFlags_WidthStretch, 1.2f);
		ImGui::TableSetupColumn("Frame", ImGuiTableColumnFlags_WidthStretch, 2.0f);
		ImGui::TableHeadersRow();

		for (const Profiling::CPUProfilerReport::ScopeReport& scopeReport : m_cpuReport.ScopeReports)
		{
			ImGui::TableNextRow();

			const float indent = static_cast<float>(scopeReport.Depth) * DEPTH_INDENT;

			ImGui::TableNextColumn();

			if (indent > 0.0f)
			{
				ImGui::Indent(indent);
			}

			ImGui::TextUnformatted(scopeReport.Name.c_str());

			if (indent > 0.0f)
			{
				ImGui::Unindent(indent);
			}

			ImGui::TableNextColumn();
			ImGui::Text("%.3f", scopeReport.Duration / frames * 1000.0f);

			ImGui::TableNextColumn();
			ImGui::Text("%.2f", static_cast<double>(scopeReport.Calls) / frames);

			ImGui::TableNextColumn();

			const std::string overlay = std::to_string(static_cast<int>(scopeReport.Percentage + 0.5f)) + " %";

			ImGui::ProgressBar(std::clamp(static_cast<float>(scopeReport.Percentage / 100.0f), 0.0f, 1.0f), ImVec2(-1.0f, 0.0f), overlay.c_str());
		}

		ImGui::EndTable();
	}
}
