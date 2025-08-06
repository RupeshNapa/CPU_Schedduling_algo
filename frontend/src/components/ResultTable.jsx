import React from "react";

const ResultTable = ({ results }) => {
  if (!results || results.length === 0) return null;

  const avgWaiting =
    results.reduce((sum, p) => sum + p.waiting, 0) / results.length;
  const avgTurnaround =
    results.reduce((sum, p) => sum + p.turnaround, 0) / results.length;

  return (
    <div style={{ marginTop: "30px" }}>
      <h2>Process Stats</h2>
      <table border="1" cellPadding="10" cellSpacing="0">
        <thead>
          <tr>
            <th>PID</th>
            <th>Arrival</th>
            <th>Burst</th>
            <th>Completion</th>
            <th>Turnaround</th>
            <th>Waiting</th>
          </tr>
        </thead>
        <tbody>
          {results.map((p) => (
            <tr key={p.pid}>
              <td>{p.pid}</td>
              <td>{p.arrival}</td>
              <td>{p.burst}</td>
              <td>{p.completion}</td>
              <td>{p.turnaround}</td>
              <td>{p.waiting}</td>
            </tr>
          ))}
        </tbody>
      </table>

      <div style={{ marginTop: "10px" }}>
        <p><strong>Average Waiting Time:</strong> {avgWaiting.toFixed(2)}</p>
        <p><strong>Average Turnaround Time:</strong> {avgTurnaround.toFixed(2)}</p>
      </div>
    </div>
  );
};

export default ResultTable;
