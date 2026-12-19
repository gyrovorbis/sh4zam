// Benchmark charts: lazy-load them and reserve their space, so the page doesn't shift.
import path from 'node:path';
import sharp from 'sharp';

export default function rehypeChartImages({ publicDir }) {
	return async (tree) => {
		const images = [];
		const visit = (node) => {
			if (node.tagName === 'img' && node.properties?.src?.startsWith('/benchmarks/')) images.push(node);
			for (const child of node.children || []) visit(child);
		};
		visit(tree);
		await Promise.all(
			images.map(async (node) => {
				const { width, height } = await sharp(path.join(publicDir, node.properties.src)).metadata();
				Object.assign(node.properties, { width, height, loading: 'lazy', decoding: 'async' });
			}),
		);
	};
}
